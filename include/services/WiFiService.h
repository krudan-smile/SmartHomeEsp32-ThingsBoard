#ifndef WIFI_SERVICE_H
#define WIFI_SERVICE_H

#include <Arduino.h>
#include <WiFi.h>
#include "models/NetworkStatus.h"

class WiFiService
{
public:
    WiFiService();
    bool begin();
    void loop();
    bool isConnected() const;
    bool reconnect();
    bool startPortal();
    const Models::NetworkStatus& getStatus() const;
    uint32_t getReconnectCount() const;

private:
    Models::NetworkStatus status{};
    uint32_t lastReconnectAttempt = 0;
    uint32_t reconnectCount = 0;
    uint32_t lastStatusUpdate = 0;
    static constexpr uint32_t RECONNECT_INTERVAL = 10000;
    void updateStatus();
    static void eventHandler(WiFiEvent_t event);
};

#endif
