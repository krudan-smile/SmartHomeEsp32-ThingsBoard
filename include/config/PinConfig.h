#ifndef PIN_CONFIG_H
#define PIN_CONFIG_H

#include <stdint.h>


namespace PinConfig
{


constexpr uint8_t HUMAN_SENSOR = 14;

constexpr uint8_t DHT11 = 25;

constexpr uint8_t RAINDROP = 33;

constexpr uint8_t BRIGHTNESS = 32;


constexpr uint8_t LED = 5;

constexpr uint8_t LASER = 23;


constexpr uint8_t WINDOW_SERVO = 17;

constexpr uint8_t DOOR_SERVO = 18;


constexpr uint8_t VOICE_TX = 13;

constexpr uint8_t VOICE_RX = 27;


constexpr uint8_t WS2812 = 16;


constexpr uint8_t BUTTON = 26;


}


#endif