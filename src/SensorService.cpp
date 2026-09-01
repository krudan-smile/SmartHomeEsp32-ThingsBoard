#include "services/SensorService.h"

#include "services/LoggerService.h"
#include <DHT.h>


//=============================================================================
// Constructor
//=============================================================================
#include "config/PinConfig.h"


SensorService::SensorService()
:
dht(
    PinConfig::DHT11,
    DHT11
)
{

}



//=============================================================================
// Begin
//=============================================================================

bool SensorService::begin()
{
     dht.begin();


    Logger.info(
        "DHT11 Sensor Started"
    );

    Logger.info(
        "Sensor Service Started"
    );


    return true;

}

void SensorService::update()
{

    float temperature =
        dht.readTemperature();

    float humidity =
        dht.readHumidity();


    if(isnan(temperature) || isnan(humidity))
    {
        Logger.error(
            "DHT11 Read Failed"
        );

        return;
    }


    data.temperature =
        temperature;


    data.humidity =
        humidity;



    char buffer[64];

    snprintf(
        buffer,
        sizeof(buffer),
        "Temp %.2f Hum %.2f",
        temperature,
        humidity
    );


    Logger.info(buffer);

}


//=============================================================================
// Loop
//=============================================================================

void SensorService::loop()
{


    unsigned long now =
        millis();



    if(
        now - lastReadTime
        <
        READ_INTERVAL
    )
    {
        return;
    }



    lastReadTime =
        now;



    readDHT();


    readHuman();


    readRain();


    readBrightness();


}



//=============================================================================
// Read DHT11
//=============================================================================

void SensorService::readDHT()
{

    float humidity =
        dht.readHumidity();


    float temperature =
        dht.readTemperature();



    if(
        isnan(humidity) ||
        isnan(temperature)
    )
    {

        Logger.error(
            "DHT11 Read Failed"
        );


        return;

    }



    data.temperature =
        temperature;


    data.humidity =
        humidity;


}



//=============================================================================
// Read Human Sensor
//=============================================================================

void SensorService::readHuman()
{


    /*
        PIR Sensor

        Dummy
    */


    data.humanDetected =
        true;


}



//=============================================================================
// Read Rain Sensor
//=============================================================================

void SensorService::readRain()
{


    /*
        Rain Drop Sensor

        Analog Value
        0 - 4095

    */


    data.rainLevel =
        1200;


}



//=============================================================================
// Read Brightness Sensor
//=============================================================================

void SensorService::readBrightness()
{


    /*
        LDR Sensor

        Analog Value
    */


    data.brightness =
        800;



}



//=============================================================================
// Get Data
//=============================================================================

const Models::SensorData&
SensorService::getData() const
{

    return data;

}
