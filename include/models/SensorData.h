#ifndef SENSOR_DATA_H
#define SENSOR_DATA_H


namespace Models
{


struct SensorData
{

    // DHT11

    float temperature = 0;

    float humidity = 0;


    // Rain

    int rainLevel = 0;


    // Light

    int brightness = 0;


    // Human

    bool humanDetected = false;


};


}


#endif