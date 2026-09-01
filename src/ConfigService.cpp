#include "services/ConfigService.h"

#include "services/LoggerService.h"


#define CONFIG_VERSION 1



ConfigService Config;



//====================================================
// Begin
//====================================================

bool ConfigService::begin()
{


    preferences.begin(
        "smarthome",
        false
    );



    if(
        preferences.isKey("device")
    )
    {


        size_t size =
            preferences.getBytesLength(
                "device"
            );



        if(size == sizeof(config))
        {


            preferences.getBytes(
                "device",
                &config,
                sizeof(config)
            );



            if(
                config.version == CONFIG_VERSION
            )
            {


                Logger.info(
                    "Config Loaded"
                );


                return true;

            }


        }



        Logger.error(
            "Config Version Invalid"
        );

    }



    //----------------------------------------
    // Create Default
    //----------------------------------------

    config.version =
        CONFIG_VERSION;



    strcpy(
        config.deviceName,
        "SmartHome Controller"
    );



    strcpy(
        config.mqttServer,
        "192.168.1.175"
    );



    config.mqttPort =  1883;

    // ============================
    // Default WiFi Configuration
    // ============================

    config.wifiSSID[0] = '\0';

    config.wifiPassword[0] = '\0';

    config.telemetryInterval =   30000;



    config.ledState =
        false;



    save(config);



    Logger.info(
        "Default Config Created"
    );



    return true;

}



//====================================================
// Get
//====================================================

const Models::SystemConfig&
ConfigService::get() const
{

    return config;

}



//====================================================
// Save
//====================================================

void ConfigService::save(
    const Models::SystemConfig& cfg
)
{


    config = cfg;



    preferences.putBytes(
        "device",
        &config,
        sizeof(config)
    );


}



//====================================================
// Reset
//====================================================

void ConfigService::reset()
{


    preferences.clear();


    Logger.info(
        "Config Reset"
    );

}