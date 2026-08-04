#include "services/WiFiService.h"

#include "config/WiFiConfig.h"
#include <WiFiManager.h>

WiFiService* instance = nullptr;



WiFiService::WiFiService()
{
    instance = this;
}



bool WiFiService::begin()
{

    WiFi.mode(WIFI_STA);


    WiFi.setHostname(
        WiFiConfig::HOSTNAME
    );


    WiFi.onEvent(
        eventHandler
    );


    WiFiManager wm;


    wm.setConfigPortalTimeout(180);


    bool result =
        wm.autoConnect(
            WiFiConfig::HOSTNAME
        );


    if(!result)
    {
        Serial.println(
            "WiFi Failed"
        );

        return false;
    }


    updateStatus();


    return true;

}



void WiFiService::loop()
{

    updateStatus();


    if(!isConnected())
    {

        if(
          millis()-lastReconnect >
          WiFiConfig::RECONNECT_INTERVAL_MS
        )
        {

            reconnect();

        }

    }

}



bool WiFiService::reconnect()
{

    lastReconnect = millis();


    status.reconnectCount++;


    WiFi.reconnect();


    return true;

}



bool WiFiService::isConnected() const
{

    return WiFi.status()
        == WL_CONNECTED;

}



const Models::NetworkStatus&
WiFiService::getStatus() const
{
    return status;
}



void WiFiService::updateStatus()
{

    status.wifiConnected =
        isConnected();


    if(status.wifiConnected)
    {

        status.wifiStatus =
        Models::ConnectionStatus::CONNECTED;


        strncpy(
            status.ssid,
            WiFi.SSID().c_str(),
            sizeof(status.ssid)-1
        );


        strncpy(
            status.ip,
            WiFi.localIP()
            .toString()
            .c_str(),
            sizeof(status.ip)-1
        );


        status.rssi =
            WiFi.RSSI();

    }


}



void WiFiService::eventHandler(
    WiFiEvent_t event
)
{

}