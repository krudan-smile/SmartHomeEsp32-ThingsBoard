#include <Arduino.h>

#include "services/WiFiService.h"
#include "config/VersionConfig.h"


WiFiService wifi;


void setup()
{

    Serial.begin(115200);


    Serial.println();


    Serial.println(
        VersionConfig::PRODUCT_NAME
    );


    Serial.println(
        VersionConfig::FIRMWARE_VERSION
    );


    wifi.begin();

}



void loop()
{

    wifi.loop();


    delay(1000);


    auto status =
        wifi.getStatus();


    Serial.print(
        "WiFi: "
    );


    Serial.println(
        status.wifiConnected
    );


}