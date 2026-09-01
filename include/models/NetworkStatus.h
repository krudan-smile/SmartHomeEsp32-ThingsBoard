#ifndef NETWORK_STATUS_H
#define NETWORK_STATUS_H

#include <Arduino.h>


namespace Models
{


enum class ConnectionStatus
{
    DISCONNECTED,
    CONNECTING,
    CONNECTED
};



struct NetworkStatus
{

    // WiFi State

    bool wifiConnected;


    ConnectionStatus wifiStatus;



    // Access Point

    char ssid[32];



    // Network Info

    char ip[20];


    int rssi;



    // Statistics

    uint32_t reconnectCount;


};



}


#endif