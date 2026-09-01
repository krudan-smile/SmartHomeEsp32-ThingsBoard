#ifndef DEVICE_INFO_H
#define DEVICE_INFO_H


#include <Arduino.h>


namespace Models
{


struct DeviceInfo
{

    const char* deviceId;
    const char* deviceName;
    const char* hardware;
    const char* firmwareVersion;
    const char* projectCode;


    DeviceInfo()
        :
        deviceId(""),
        deviceName(""),
        hardware(""),
        firmwareVersion(""),
        projectCode("")
    {
    }



    DeviceInfo(
        const char* id,
        const char* name,
        const char* hw,
        const char* fw,
        const char* project
    )
        :
        deviceId(id),
        deviceName(name),
        hardware(hw),
        firmwareVersion(fw),
        projectCode(project)
    {
    }


};


}


#endif