#ifndef SENSOR_DATA_H
#define SENSOR_DATA_H

#include <Arduino.h>
#include "ModelTypes.h"

/**
 * ============================================================================
 * SmartHomeESP32
 * Sensor Data Model
 * ============================================================================
 */

namespace Models
{

struct SensorData
{
    //==========================================================================
    // DHT11
    //==========================================================================

    float temperature = NAN;
    float humidity = NAN;

    //==========================================================================
    // Analog Sensors
    //==========================================================================

    uint16_t lightLevel = 0;      // ADC Raw Value
    uint16_t rainLevel = 0;       // ADC Raw Value

    //==========================================================================
    // Digital Sensors
    //==========================================================================

    bool motionDetected = false;

    //==========================================================================
    // Signal Quality
    //==========================================================================

    bool temperatureValid = false;
    bool humidityValid = false;
    bool lightValid = false;
    bool rainValid = false;
    bool motionValid = false;

    SensorStatus status = SensorStatus::OK;

    //==========================================================================
    // Timestamp
    //==========================================================================

    uint32_t timestamp = 0;

    //==========================================================================
    // Utility
    //==========================================================================

    void clear()
    {
        temperature = NAN;
        humidity = NAN;

        lightLevel = 0;
        rainLevel = 0;

        motionDetected = false;

        temperatureValid = false;
        humidityValid = false;
        lightValid = false;
        rainValid = false;
        motionValid = false;

        status = SensorStatus::OK;

        timestamp = 0;
    }

    bool isValid() const
    {
        return temperatureValid ||
               humidityValid ||
               lightValid ||
               rainValid ||
               motionValid;
    }
};

} // namespace Models

#endif // SENSOR_DATA_H