#ifndef WIFI_SERVICE_H
#define WIFI_SERVICE_H


#include <Arduino.h>
#include <WiFi.h>

#include "models/NetworkStatus.h"


class WiFiService
{

public:

    WiFiService();


    bool begin();


    void loop();


    bool isConnected() const;


    bool reconnect();

    bool startPortal();
    const Models::NetworkStatus&
    getStatus() const;



private:

    Models::NetworkStatus status;


    uint32_t lastReconnect = 0;


    void updateStatus();


    static void eventHandler(
        WiFiEvent_t event
    );


};


#endif