#ifndef TELEMETRY_SERVICE_H
#define TELEMETRY_SERVICE_H


#include <Arduino.h>

#include "models/TelemetryPayload.h"
#include "services/ThingsBoardService.h"


/**
 * ============================================================================
 * SmartHomeESP32
 * Telemetry Service
 * ============================================================================
 *
 * Application Data Layer
 *
 * Responsibilities:
 *
 * - Receive TelemetryPayload
 * - Convert Model -> JSON
 * - Send to ThingsBoardService
 *
 *
 * Flow:
 *
 * Sensor
 *   |
 *   v
 * TelemetryPayload
 *   |
 *   v
 * TelemetryService
 *   |
 *   v
 * ThingsBoardService
 *   |
 *   v
 * MQTT
 *
 * ============================================================================
 */


class TelemetryService
{


public:


    /**
     * Constructor
     */
    explicit TelemetryService(
        ThingsBoardService& thingsBoard
    );



    /**
     * Initialize Service
     */
    bool begin();



    /**
     * Send telemetry payload
     */
    bool send(
        const Models::TelemetryPayload& payload
    );

    bool sendState(
        const Models::ActuatorState& state
    );



private:


    ThingsBoardService& thingsBoardService;



    /**
     * Convert payload to JSON
     */
    String buildJson(
    const Models::TelemetryPayload& payload
);



};


#endif // TELEMETRY_SERVICE_H