#ifndef MQTT_SERVICE_H
#define MQTT_SERVICE_H

#include <Arduino.h>
#include <WiFiClient.h>
#include <PubSubClient.h>

#include "config/Config.h"
#include "models/NetworkStatus.h"
#include "services/WiFiService.h"

/**
 * ============================================================================
 * SmartHomeESP32
 * MQTT Service
 * ============================================================================
 */

class MQTTService
{
public:

    using MessageCallback =
        std::function<void(const char* topic,
                           const uint8_t* payload,
                           size_t length)>;

    explicit MQTTService(WiFiService& wifiService);

    //=========================================================================
    // Lifecycle
    //=========================================================================

    bool begin();

    void loop();

    //=========================================================================
    // Connection
    //=========================================================================

    bool connect();

    void disconnect();

    bool reconnect();

    bool isConnected() const;

    //=========================================================================
    // Publish / Subscribe
    //=========================================================================

    bool publish(const char* topic,
                 const char* payload,
                 bool retained = false);

    bool subscribe(const char* topic);

    bool unsubscribe(const char* topic);

    //=========================================================================
    // Callback
    //=========================================================================

    void setMessageCallback(MessageCallback callback);

    //=========================================================================
    // Status
    //=========================================================================

    const Models::NetworkStatus& getStatus() const;

private:

    WiFiService& m_wifiService;

    WiFiClient m_wifiClient;

    PubSubClient m_client;

    Models::NetworkStatus m_status;

    MessageCallback m_callback;

    uint32_t m_lastReconnect = 0;

    //=========================================================================
    // Internal
    //=========================================================================

    void updateStatus();

    void handleReconnect();

    static void onMessage(char* topic,
                          uint8_t* payload,
                          unsigned int length);
};

#endif // MQTT_SERVICE_H