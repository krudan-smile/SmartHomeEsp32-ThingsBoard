#ifndef DEVICE_INFO_H
#define DEVICE_INFO_H

#include <Arduino.h>

/**
 * ============================================================================
 * SmartHomeESP32
 * Device Information Model
 * ============================================================================
 */

namespace Models
{

struct DeviceInfo
{
    //==========================================================================
    // Network
    //==========================================================================

    char hostname[32] = {0};
    char macAddress[18] = {0};
    char ipAddress[16] = {0};

    //==========================================================================
    // Hardware
    //==========================================================================

    uint32_t chipId = 0;

    uint32_t cpuFrequencyMHz = 0;

    uint32_t flashSize = 0;

    uint32_t sketchSize = 0;

    uint32_t freeSketchSpace = 0;

    uint32_t freeHeap = 0;

    //==========================================================================
    // Runtime
    //==========================================================================

    uint32_t uptimeSeconds = 0;

    //==========================================================================
    // Utility
    //==========================================================================

    void clear()
    {
        memset(this, 0, sizeof(DeviceInfo));
    }

    bool isValid() const
    {
        return hostname[0] != '\0';
    }
};

} // namespace Models

#endif // DEVICE_INFO_H