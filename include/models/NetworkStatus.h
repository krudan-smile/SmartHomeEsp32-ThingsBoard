#ifndef NETWORK_STATUS_H
#define NETWORK_STATUS_H

#include <Arduino.h>
#include "ModelTypes.h"

namespace Models
{

struct NetworkStatus
{

    ConnectionStatus wifiStatus =
        ConnectionStatus::DISCONNECTED;


    bool wifiConnected = false;


    char ssid[33] = {0};


    char ip[16] = {0};


    char gateway[16] = {0};


    int32_t rssi = 0;


    uint32_t reconnectCount = 0;


    uint32_t timestamp = 0;


    void clear()
    {
        memset(this,0,sizeof(NetworkStatus));
    }


};

}

#endif