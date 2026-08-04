#ifndef DEVICE_STATE_H
#define DEVICE_STATE_H

#include <Arduino.h>
#include "ModelTypes.h"

/**
 * ============================================================================
 * SmartHomeESP32
 * Device State Model
 * ============================================================================
 */

namespace Models
{

struct DeviceState
{
    //==========================================================================
    // Door
    //==========================================================================

    DoorState door = DoorState::CLOSED;

    //==========================================================================
    // Window
    //==========================================================================

    DoorState window = DoorState::CLOSED;

    //==========================================================================
    // LED
    //==========================================================================

    PowerState led = PowerState::OFF;

    //==========================================================================
    // Laser
    //==========================================================================

    PowerState laser = PowerState::OFF;

    //==========================================================================
    // RGB LED
    //==========================================================================

    PowerState rgbPower = PowerState::OFF;

    RGBMode rgbMode = RGBMode::OFF;

    uint8_t red = 0;
    uint8_t green = 0;
    uint8_t blue = 0;

    uint8_t brightness = 100;

    //==========================================================================
    // Voice Module
    //==========================================================================

    bool voiceBusy = false;

    uint16_t currentVoiceId = 0;

    //==========================================================================
    // RFID
    //==========================================================================

    bool cardPresent = false;

    //==========================================================================
    // Last Update
    //==========================================================================

    uint32_t timestamp = 0;

    //==========================================================================
    // Utility
    //==========================================================================

    void clear()
    {
        door = DoorState::CLOSED;
        window = DoorState::CLOSED;

        led = PowerState::OFF;
        laser = PowerState::OFF;

        rgbPower = PowerState::OFF;
        rgbMode = RGBMode::OFF;

        red = 0;
        green = 0;
        blue = 0;

        brightness = 100;

        voiceBusy = false;
        currentVoiceId = 0;

        cardPresent = false;

        timestamp = 0;
    }

    bool hasLightingEnabled() const
    {
        return led == PowerState::ON ||
               laser == PowerState::ON ||
               rgbPower == PowerState::ON;
    }

    bool isDoorOpen() const
    {
        return door == DoorState::OPEN;
    }

    bool isWindowOpen() const
    {
        return window == DoorState::OPEN;
    }
};

} // namespace Models

#endif // DEVICE_STATE_H