#ifndef THINGSBOARD_SERVICE_H
#define THINGSBOARD_SERVICE_H


#include <Arduino.h>

#include "services/MQTTService.h"


/**
 * ============================================================================
 * SmartHomeESP32
 * ThingsBoard Service
 * ============================================================================
 *
 * ThingsBoard MQTT Protocol Layer
 *
 * Responsible:
 * - Telemetry
 * - Attributes
 * - RPC Subscribe
 *
 * ============================================================================
 */


class ThingsBoardService
{

public:


    explicit ThingsBoardService(
        MQTTService& mqtt
    );



    bool begin();



    void loop();



    bool sendTelemetry(
        const char* json
    );



    bool sendAttributes(
        const char* json
    );



private:

    MQTTService& mqttService;


    static const char* TELEMETRY_TOPIC;


    static const char* ATTRIBUTES_TOPIC;


};



#endif