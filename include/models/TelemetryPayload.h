#ifndef TELEMETRY_PAYLOAD_H
#define TELEMETRY_PAYLOAD_H

#include <Arduino.h>
#include "models/DeviceInfo.h"
#include "models/NetworkStatus.h"
#include "models/SystemHealth.h"
#include "models/SensorData.h"
#include "models/ActuatorState.h"

namespace Models
{
struct TelemetryPayload
{
    DeviceInfo device;
    SensorData sensors;
    NetworkStatus network;
    SystemHealth health;
    unsigned long uptime = 0;
    ActuatorState actuators;
};
}

#endif
