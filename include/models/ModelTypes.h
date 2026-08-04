#ifndef MODEL_TYPES_H
#define MODEL_TYPES_H

#include <Arduino.h>

/**
 * ============================================================================
 * SmartHomeESP32
 * Common Model Types
 * ============================================================================
 */

namespace Models
{

//=============================================================================
// Connection Status
//=============================================================================

enum class ConnectionStatus : uint8_t
{
    DISCONNECTED = 0,
    CONNECTING,
    CONNECTED,
    RECONNECTING,
    ERROR
};

//=============================================================================
// Device Power State
//=============================================================================

enum class PowerState : uint8_t
{
    OFF = 0,
    ON
};

//=============================================================================
// Door / Window State
//=============================================================================

enum class DoorState : uint8_t
{
    CLOSED = 0,
    OPEN,
    OPENING,
    CLOSING,
    UNKNOWN
};

//=============================================================================
// RGB Mode
//=============================================================================

enum class RGBMode : uint8_t
{
    OFF = 0,
    SOLID,
    BLINK,
    BREATH,
    RAINBOW
};

//=============================================================================
// System State
//=============================================================================

enum class SystemState : uint8_t
{
    BOOTING = 0,
    RUNNING,
    WARNING,
    ERROR,
    UPDATING,
    RESTARTING
};

//=============================================================================
// Sensor Status
//=============================================================================

enum class SensorStatus : uint8_t
{
    OK = 0,
    WARNING,
    ERROR,
    NOT_AVAILABLE
};

//=============================================================================
// MQTT Publish Result
//=============================================================================

enum class PublishResult : uint8_t
{
    SUCCESS = 0,
    FAILED,
    TIMEOUT,
    NOT_CONNECTED
};

//=============================================================================
// RPC Result
//=============================================================================

enum class RPCResult : uint8_t
{
    SUCCESS = 0,
    INVALID_METHOD,
    INVALID_PARAMETER,
    DEVICE_BUSY,
    FAILED
};

} // namespace Models

#endif // MODEL_TYPES_H