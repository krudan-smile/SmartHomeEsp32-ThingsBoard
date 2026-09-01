#ifndef THINGSBOARD_CONFIG_H
#define THINGSBOARD_CONFIG_H

#include <Arduino.h>

/**
 * ============================================================================
 * SmartHomeESP32
 * ThingsBoard Configuration
 * Version : 1.0.0
 * ============================================================================
 */

namespace ThingsBoardConfig
{
    //==========================================================================
    // Device Information
    //==========================================================================

    // constexpr char DEVICE_NAME[] = "SmartHomeESP32";

    // constexpr char DEVICE_TYPE[] = "SmartHome";

    //==========================================================================
    // MQTT Server
    //==========================================================================

    // // constexpr char SERVER[] = "192.168.1.175";

    // constexpr uint16_t PORT = 1883;

    constexpr bool USE_TLS = false;

    //==========================================================================
    // Device Access Token
    //==========================================================================

    // constexpr char ACCESS_TOKEN[] =
    //     "xiL9Llur4oYjT7c0J5fX";

    //==========================================================================
    // MQTT Topics (ThingsBoard Standard)
    //==========================================================================

    constexpr char TELEMETRY_TOPIC[] =
        "v1/devices/me/telemetry";

    constexpr char ATTRIBUTE_TOPIC[] =
        "v1/devices/me/attributes";

    constexpr char RPC_REQUEST_TOPIC[] =
        "v1/devices/me/rpc/request/+";

    constexpr char RPC_RESPONSE_TOPIC[] =
        "v1/devices/me/rpc/response/";

    constexpr char ATTRIBUTE_REQUEST_TOPIC[] =
        "v1/devices/me/attributes/request/";

    constexpr char ATTRIBUTE_RESPONSE_TOPIC[] =
        "v1/devices/me/attributes/response/";

    //==========================================================================
    // HTTP API (Reserved)
    //==========================================================================

    constexpr char HTTP_API_PREFIX[] =
        "/api/v1/";

    //==========================================================================
    // OTA (Reserved)
    //==========================================================================

    constexpr bool ENABLE_OTA = true;

    constexpr char OTA_TITLE[] = "SmartHomeESP32";

}

#endif // THINGSBOARD_CONFIG_H