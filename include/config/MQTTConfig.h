#ifndef MQTT_CONFIG_H
#define MQTT_CONFIG_H

#include <Arduino.h>

/**
 * ============================================================================
 * SmartHomeESP32
 * MQTT Configuration
 * Version : 1.0.0
 * ============================================================================
 */

namespace MQTTConfig
{
    //==========================================================================
    // Client
    //==========================================================================

    constexpr char CLIENT_ID_PREFIX[] = "SmartHomeESP32-";

    constexpr bool CLEAN_SESSION = true;

    constexpr uint16_t KEEP_ALIVE_SEC = 60;

    constexpr uint16_t SOCKET_TIMEOUT_SEC = 15;

    //==========================================================================
    // Buffer
    //==========================================================================

    constexpr size_t MQTT_BUFFER_SIZE = 1024;

    constexpr size_t MQTT_MAX_PACKET_SIZE = 1024;

    //==========================================================================
    // Reconnect
    //==========================================================================

    constexpr bool AUTO_RECONNECT = true;

    constexpr uint8_t MAX_RECONNECT_RETRY = 255;

    constexpr uint32_t RECONNECT_INTERVAL_MS = 5000;

    //==========================================================================
    // Publish
    //==========================================================================

    constexpr bool RETAIN = false;

    constexpr uint8_t QOS = 0;

    //==========================================================================
    // Telemetry
    //==========================================================================

    constexpr uint32_t TELEMETRY_INTERVAL_MS = 5000;

    constexpr uint32_t HEALTH_INTERVAL_MS = 30000;

    constexpr uint32_t ATTRIBUTE_INTERVAL_MS = 60000;

    //==========================================================================
    // Debug
    //==========================================================================

    constexpr bool ENABLE_LOG = true;

    constexpr bool PRINT_PAYLOAD = false;

    constexpr bool PRINT_TOPIC = true;

}

#endif // MQTT_CONFIG_H