#ifndef TELEMETRY_PAYLOAD_H
#define TELEMETRY_PAYLOAD_H

#include <Arduino.h>

#include "SensorData.h"
#include "DeviceState.h"
#include "NetworkStatus.h"
#include "SystemHealth.h"

/**
 * ============================================================================
 * SmartHomeESP32
 * Telemetry Payload Model
 * ============================================================================
 */

namespace Models
{

struct TelemetryPayload
{
    //==========================================================================
    // Device Data
    //==========================================================================

    SensorData sensor;

    DeviceState device;

    NetworkStatus network;

    SystemHealth health;

    //==========================================================================
    // Telemetry Timestamp (Unix Time)
    //==========================================================================

    uint32_t timestamp = 0;

    //==========================================================================
    // Utility
    //==========================================================================

    void clear()
    {
        sensor.clear();
        device.clear();
        network.clear();
        health.clear();

        timestamp = 0;
    }

    bool isValid() const
    {
        return sensor.isValid();
    }
};

} // namespace Models

#endif // TELEMETRY_PAYLOAD_H