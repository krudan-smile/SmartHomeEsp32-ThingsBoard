#ifndef SENSOR_SERVICE_H
#define SENSOR_SERVICE_H


#include <Arduino.h>

#include "models/SensorData.h"
#include <DHT.h>



class SensorService
{


public:


    // Constructor

    SensorService();



    // Initialize Sensors

    bool begin();
    void update();


    // Non-blocking Loop

    void loop();



    // Get Current Sensor Data

    const Models::SensorData&
    getData() const;



private:


    Models::SensorData data;

    DHT dht;


    unsigned long lastReadTime = 0;



    static constexpr unsigned long READ_INTERVAL = 2000;



    // Sensor Read Functions

    void readDHT();


    void readHuman();


    void readRain();


    void readBrightness();



};



#endif