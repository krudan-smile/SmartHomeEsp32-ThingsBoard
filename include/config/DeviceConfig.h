#ifndef DEVICE_CONFIG_H
#define DEVICE_CONFIG_H

#include <Arduino.h>

#include "models/DeviceInfo.h"



namespace DeviceInfoConfig
{


constexpr char DEVICE_ID[] =
    "KP-ESP32-V1-00001";


constexpr char DEVICE_NAME[] =
    "SmartHome Controller";


constexpr char HARDWARE[] =
    "ESP32";


constexpr char FIRMWARE_VERSION[] =
    "1.0.0";


constexpr char PROJECT_CODE[] =
    "SmartHome-V1";



inline Models::DeviceInfo getDeviceInfo()
{

    return Models::DeviceInfo
    {
        DEVICE_ID,
        DEVICE_NAME,
        HARDWARE,
        FIRMWARE_VERSION,
        PROJECT_CODE
    };

}


}


#endif