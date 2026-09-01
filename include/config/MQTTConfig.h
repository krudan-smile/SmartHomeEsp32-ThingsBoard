#ifndef MQTT_CONFIG_H
#define MQTT_CONFIG_H

#include <Arduino.h>

/**
 * ============================================================================
 * SmartHomeESP32
 * MQTT Configuration
 * ============================================================================
 *
 * MQTT Broker:
 * ThingsBoard CE on Raspberry Pi 5
 *
 * Protocol:
 * MQTT TCP
 *
 * Port:
 * 1883
 *
 * Authentication:
 * ThingsBoard Device Access Token
 *
 * ============================================================================
 */

namespace MQTTConfig
{

//=============================================================================
// MQTT Broker
//=============================================================================

constexpr char SERVER[] =
    "192.168.1.175";


constexpr uint16_t PORT =
    1883;


//=============================================================================
// ThingsBoard Device Token
//=============================================================================

constexpr char TOKEN[] =
    "xiL9Llur4oYjT7c0J5fX";


//=============================================================================
// MQTT Connection
//=============================================================================

constexpr uint16_t KEEP_ALIVE =
    60;


// Reconnect interval
constexpr uint32_t RECONNECT_INTERVAL_MS =   5000;

//=============================================================================
// Device Status
//=============================================================================

constexpr char STATUS_TOPIC[] =
    "v1/devices/me/telemetry";

constexpr char ONLINE_PAYLOAD[] =
    "{\"device_status\":\"online\"}";

constexpr char OFFLINE_PAYLOAD[] =
    "{\"device_status\":\"offline\"}";
//=============================================================================
// MQTT Buffer
//=============================================================================

constexpr uint16_t BUFFER_SIZE =   1024;


//=============================================================================
// Client Identification
//=============================================================================

constexpr char CLIENT_PREFIX[] =
    "SmartHomeESP32";


}

#endif // MQTT_CONFIG_H