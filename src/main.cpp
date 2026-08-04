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


    Serial.println();

Serial.println("===== Network Status =====");

Serial.print("Connected : ");
Serial.println(status.wifiConnected);

Serial.print("SSID      : ");
Serial.println(status.ssid);

Serial.print("IP        : ");
Serial.println(status.ip);

Serial.print("RSSI      : ");
Serial.println(status.rssi);

Serial.print("Reconnect : ");
Serial.println(status.reconnectCount);

Serial.println("==========================");


}