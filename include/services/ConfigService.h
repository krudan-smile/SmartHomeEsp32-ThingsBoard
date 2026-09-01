#ifndef CONFIG_SERVICE_H
#define CONFIG_SERVICE_H


#include <Arduino.h>
#include <Preferences.h>

#include "models/SystemConfig.h"


class ConfigService
{


public:


    bool begin();

    const Models::SystemConfig& get() const;
    
    void save(
        const Models::SystemConfig& config
    );


    void reset();



private:


    Preferences preferences;


    Models::SystemConfig config;



};



extern ConfigService Config;


#endif