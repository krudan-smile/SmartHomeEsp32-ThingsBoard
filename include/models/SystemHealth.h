#ifndef SYSTEM_HEALTH_H
#define SYSTEM_HEALTH_H

#include <Arduino.h>

namespace Models
{
struct SystemHealth
{
    uint32_t freeHeap = 0;
    uint32_t minFreeHeap = 0;
    bool mqtt = false;
    bool wifi = false;
    uint32_t mqttReconnects = 0;
    uint32_t wifiReconnects = 0;
    uint32_t telemetryFailures = 0;
    uint32_t rpcErrors = 0;
    uint32_t restartCount = 0;
    uint32_t lastResetReason = 0;
};
}

#endif
