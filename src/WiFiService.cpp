#include "services/WiFiService.h"

#include <WiFiManager.h>
#include "services/LoggerService.h"
#include "config/WiFiConfig.h"

WiFiService::WiFiService() {}

bool WiFiService::begin()
{
    Logger.info("WiFi Service Starting");
    WiFi.mode(WIFI_STA);
    WiFi.setHostname(WiFiConfig::HOSTNAME);
    WiFi.onEvent(eventHandler);

    WiFiManager wm;
    wm.setConnectTimeout(WiFiConfig::CONNECT_TIMEOUT_MS / 1000);
    wm.setConfigPortalTimeout(180);
    wm.setDebugOutput(false);

    if (!wm.autoConnect(WiFiConfig::HOSTNAME))
    {
        Logger.error("WiFi initial connection failed");
        updateStatus();
        return false;
    }

    updateStatus();
    Logger.info("WiFi Connected");
    return true;
}

void WiFiService::loop()
{
    updateStatus();

    if (isConnected())
        return;

    const uint32_t now = millis();
    if (now - lastReconnectAttempt >= RECONNECT_INTERVAL)
    {
        lastReconnectAttempt = now;
        reconnect();
    }
}

bool WiFiService::isConnected() const
{
    return WiFi.status() == WL_CONNECTED;
}

bool WiFiService::reconnect()
{
    if (isConnected())
        return true;

    reconnectCount++;
    Logger.warning("WiFi Reconnecting...");
    WiFi.reconnect();
    return false;
}

bool WiFiService::startPortal()
{
    Logger.info("Starting WiFi Portal");
    WiFiManager wm;
    wm.setConfigPortalTimeout(180);
    wm.setDebugOutput(false);
    return wm.startConfigPortal(WiFiConfig::HOSTNAME);
}

void WiFiService::updateStatus()
{
    status.wifiConnected = isConnected();
    status.reconnectCount = reconnectCount;

    if (status.wifiConnected)
    {
        status.wifiStatus = Models::ConnectionStatus::CONNECTED;
        strncpy(status.ssid, WiFi.SSID().c_str(), sizeof(status.ssid) - 1);
        status.ssid[sizeof(status.ssid) - 1] = '\0';
        strncpy(status.ip, WiFi.localIP().toString().c_str(), sizeof(status.ip) - 1);
        status.ip[sizeof(status.ip) - 1] = '\0';
        status.rssi = WiFi.RSSI();
    }
    else
    {
        status.wifiStatus = Models::ConnectionStatus::DISCONNECTED;
        status.ssid[0] = '\0';
        strncpy(status.ip, "0.0.0.0", sizeof(status.ip) - 1);
        status.ip[sizeof(status.ip) - 1] = '\0';
        status.rssi = 0;
    }
}

void WiFiService::eventHandler(WiFiEvent_t event)
{
    switch (event)
    {
        case ARDUINO_EVENT_WIFI_STA_CONNECTED:
            Logger.info("WiFi Connected Event");
            break;
        case ARDUINO_EVENT_WIFI_STA_GOT_IP:
            Logger.info("WiFi IP Acquired");
            break;
        case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
            Logger.warning("WiFi Disconnected");
            break;
        default:
            break;
    }
}

const Models::NetworkStatus& WiFiService::getStatus() const { return status; }
uint32_t WiFiService::getReconnectCount() const { return reconnectCount; }
