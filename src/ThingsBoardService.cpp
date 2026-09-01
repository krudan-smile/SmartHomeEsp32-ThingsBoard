#include "services/ThingsBoardService.h"
#include "services/LoggerService.h"
#include "config/ThingsBoardConfig.h"

const char* ThingsBoardService::TELEMETRY_TOPIC = ThingsBoardConfig::TELEMETRY_TOPIC;
const char* ThingsBoardService::ATTRIBUTES_TOPIC = ThingsBoardConfig::ATTRIBUTE_TOPIC;

ThingsBoardService::ThingsBoardService(MQTTService& mqtt)
    : mqttService(mqtt)
{
}

bool ThingsBoardService::begin()
{
    Logger.info("ThingsBoard Service Started");
    return true;
}

void ThingsBoardService::loop()
{
}

bool ThingsBoardService::sendTelemetry(const char* json)
{
    if (!mqttService.isConnected())
    {
        Logger.warning("TB Telemetry skipped: MQTT offline");
        return false;
    }

    const bool result = mqttService.publish(TELEMETRY_TOPIC, json);
    if (result)
        Logger.info("TB Telemetry sent");
    else
        Logger.error("TB Telemetry publish failed");
    return result;
}

bool ThingsBoardService::sendAttributes(const char* json)
{
    if (!mqttService.isConnected())
        return false;
    return mqttService.publish(ATTRIBUTES_TOPIC, json);
}
