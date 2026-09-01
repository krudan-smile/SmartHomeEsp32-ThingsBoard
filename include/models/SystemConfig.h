#ifndef SYSTEM_CONFIG_MODEL_H
#define SYSTEM_CONFIG_MODEL_H

#include <Arduino.h>


namespace Models
{

struct SystemConfig
{
    uint16_t version;
    char deviceName[32];

    char mqttServer[64];

    int mqttPort;
    char wifiSSID[32];

    char wifiPassword[64];

    uint32_t telemetryInterval;


    bool ledState;


};


}


#endif