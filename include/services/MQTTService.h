#ifndef MQTT_SERVICE_H
#define MQTT_SERVICE_H

#include <Arduino.h>
#include <WiFiClient.h>
#include <PubSubClient.h>
#include "services/CommandRouter.h"
#include "services/WiFiService.h"
#include "config/MQTTConfig.h"

class MQTTService
{
public:
    using MessageCallback = void (*)(const char* topic, const uint8_t* payload, size_t length);
    explicit MQTTService(WiFiService& wifi);

    bool begin();
    void loop();
    bool connect();
    void disconnect();
    bool reconnect();
    bool isConnected();

    bool publish(const char* topic, const char* payload, bool retained = false);
    bool subscribe(const char* topic);
    void setCallback(MessageCallback callback);
    void setCommandRouter(CommandRouter& router);

    uint32_t getReconnectCount() const;
    uint32_t getRpcErrorCount() const;
    int getLastError() const;

private:
    WiFiService& wifiService;
    WiFiClient wifiClient;
    PubSubClient mqttClient;
    MessageCallback messageCallback = nullptr;
    CommandRouter* commandRouter = nullptr;
    uint32_t lastReconnect = 0;
    uint32_t reconnectCount = 0;
    uint32_t rpcErrorCount = 0;
    int lastError = 0;

    static MQTTService* instance;
    bool connectInternal();
    void handleMessage(char* topic, uint8_t* payload, unsigned int length);
    static void mqttCallback(char* topic, uint8_t* payload, unsigned int length);
    bool subscribeRpc();
};

#endif
