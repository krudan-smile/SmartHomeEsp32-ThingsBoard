#ifndef WIFI_CONFIG_H
#define WIFI_CONFIG_H

#include <Arduino.h>

namespace WiFiConfig
{

// WiFiManager Mode
constexpr bool USE_WIFI_MANAGER = true;


// Hostname
constexpr char HOSTNAME[] =
    "SmartHomeESP32";


// Reconnect
constexpr uint32_t RECONNECT_INTERVAL_MS =
    5000;


// Timeout
constexpr uint32_t CONNECT_TIMEOUT_MS =
    15000;


}

#endif