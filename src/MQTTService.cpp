#include "services/MQTTService.h"

#include <ArduinoJson.h>
#include "services/LoggerService.h"
#include "config/ThingsBoardConfig.h"

MQTTService* MQTTService::instance = nullptr;

MQTTService::MQTTService(WiFiService& wifi)
    : wifiService(wifi), mqttClient(wifiClient)
{
    instance = this;
}

bool MQTTService::begin()
{
    mqttClient.setServer(MQTTConfig::SERVER, MQTTConfig::PORT);
    mqttClient.setKeepAlive(MQTTConfig::KEEP_ALIVE);
    mqttClient.setBufferSize(MQTTConfig::BUFFER_SIZE);
    mqttClient.setCallback(mqttCallback);
    Logger.info("MQTT Service Started");
    return true;
}

void MQTTService::loop()
{
    if (!wifiService.isConnected())
        return;

    if (!mqttClient.connected())
    {
        const uint32_t now = millis();
        if (now - lastReconnect >= MQTTConfig::RECONNECT_INTERVAL_MS)
        {
            lastReconnect = now;
            reconnect();
        }
        return;
    }

    if (!mqttClient.loop())
    {
        lastError = mqttClient.state();
    }
}

bool MQTTService::connect()
{
    return connectInternal();
}

bool MQTTService::reconnect()
{
    if (mqttClient.connected())
        return true;

    reconnectCount++;
    Logger.info("MQTT Connecting...");
    return connectInternal();
}

bool MQTTService::connectInternal()
{
    if (!wifiService.isConnected())
        return false;

    char clientId[64];
    snprintf(clientId, sizeof(clientId), "%s-%08lX", MQTTConfig::CLIENT_PREFIX,
             static_cast<unsigned long>(ESP.getEfuseMac()));

    const bool result = mqttClient.connect(
        clientId,
        MQTTConfig::TOKEN,
        nullptr,
        MQTTConfig::STATUS_TOPIC,
        0,
        true,
        MQTTConfig::OFFLINE_PAYLOAD
    );

    if (!result)
    {
        lastError = mqttClient.state();
        char msg[96];
        snprintf(msg, sizeof(msg), "MQTT Connection Failed, state=%d", lastError);
        Logger.error(msg);
        return false;
    }

    Logger.info("MQTT Connected");

    if (!mqttClient.publish(MQTTConfig::STATUS_TOPIC, MQTTConfig::ONLINE_PAYLOAD, true))
        Logger.warning("MQTT online status publish failed");
    else
        Logger.info("Device Status: ONLINE");

    if (!subscribeRpc())
        Logger.error("RPC Subscribe Failed");

    return true;
}

bool MQTTService::subscribeRpc()
{
    const bool result = mqttClient.subscribe(ThingsBoardConfig::RPC_REQUEST_TOPIC);
    if (result)
        Logger.info("RPC Subscribe OK");
    return result;
}

void MQTTService::disconnect()
{
    if (mqttClient.connected())
        mqttClient.disconnect();
}

bool MQTTService::isConnected()
{
    return mqttClient.connected();
}

bool MQTTService::publish(const char* topic, const char* payload, bool retained)
{
    if (topic == nullptr || payload == nullptr || !mqttClient.connected())
        return false;

    if (strlen(payload) + 1 > MQTTConfig::BUFFER_SIZE)
    {
        Logger.error("MQTT payload exceeds configured buffer");
        return false;
    }

    const bool result = mqttClient.publish(topic, payload, retained);
    if (!result)
    {
        lastError = mqttClient.state();
        Logger.error("MQTT publish failed");
    }
    return result;
}

bool MQTTService::subscribe(const char* topic)
{
    if (topic == nullptr || !mqttClient.connected())
        return false;
    return mqttClient.subscribe(topic);
}

void MQTTService::setCallback(MessageCallback callback) { messageCallback = callback; }
void MQTTService::setCommandRouter(CommandRouter& router) { commandRouter = &router; }

void MQTTService::mqttCallback(char* topic, uint8_t* payload, unsigned int length)
{
    if (instance != nullptr)
        instance->handleMessage(topic, payload, length);
}

void MQTTService::handleMessage(char* topic, uint8_t* payload, unsigned int length)
{
    if (topic == nullptr || payload == nullptr || length == 0 || length >= MQTTConfig::BUFFER_SIZE)
    {
        rpcErrorCount++;
        Logger.error("MQTT message rejected: invalid size");
        return;
    }

    if (messageCallback != nullptr)
        messageCallback(topic, payload, length);

    Logger.info("MQTT Message Received");
    Logger.info(topic);

    // Debug the exact bytes received from ThingsBoard. This is intentionally
    // length-bounded and does not assume the MQTT payload is null-terminated.
#if DEBUG_TELEMETRY
    Serial.print("[DEBUG] MQTT Payload: ");
    Serial.write(payload, length);
    Serial.println();
#endif

    JsonDocument doc;
    const DeserializationError error = deserializeJson(doc, payload, length);
    if (error)
    {
        rpcErrorCount++;
        Logger.error("RPC JSON Error");
        return;
    }

    // ArduinoJson 7: explicitly extract the string instead of relying on the
    // operator| default-value conversion. This avoids ambiguity with nullptr
    // and makes RPC parsing deterministic.
    const char* method = doc["method"].as<const char*>();
    JsonVariant params = doc["params"];
    if (method == nullptr)
    {
        rpcErrorCount++;
        Logger.error("RPC Method Missing");
        return;
    }

    if (commandRouter == nullptr)
    {
        rpcErrorCount++;
        Logger.error("RPC CommandRouter Not Configured");
        return;
    }

    JsonDocument response;
    const bool handled = commandRouter->handle(method, params, response);

    const char* slash = strrchr(topic, '/');
    if (slash == nullptr || *(slash + 1) == '\0')
    {
        rpcErrorCount++;
        Logger.error("Invalid RPC Topic");
        return;
    }

    char responseTopic[96];
    snprintf(responseTopic, sizeof(responseTopic), "%s%s", ThingsBoardConfig::RPC_RESPONSE_TOPIC, slash + 1);

    String responsePayload;
    serializeJson(response, responsePayload);

    if (!mqttClient.publish(responseTopic, responsePayload.c_str()))
    {
        rpcErrorCount++;
        Logger.error("RPC Response Publish Failed");
        return;
    }

    if (handled)
        Logger.info("RPC Response Sent");
    else
        Logger.warning("RPC Response Sent: command rejected");
}

uint32_t MQTTService::getReconnectCount() const { return reconnectCount; }
uint32_t MQTTService::getRpcErrorCount() const { return rpcErrorCount; }
int MQTTService::getLastError() const { return lastError; }
