#include "services/ActuatorService.h"

#include "config/PinConfig.h"
#include "services/LoggerService.h"

bool ActuatorService::begin()
{
    pinMode(PinConfig::LED, OUTPUT);
    pinMode(PinConfig::LASER, OUTPUT);

    digitalWrite(PinConfig::LED, LOW);
    digitalWrite(PinConfig::LASER, LOW);

    state.led = false;
    state.laser = false;
    state.servoAngle = 0;

    Logger.info("Actuator Service Started");
    return true;
}

void ActuatorService::setLED(bool value)
{
    if (state.led == value)
        return;

    digitalWrite(PinConfig::LED, value ? HIGH : LOW);
    state.led = (digitalRead(PinConfig::LED) == HIGH);
    Logger.info(state.led ? "LED ON" : "LED OFF");
}

void ActuatorService::setLASER(bool value)
{
    if (state.laser == value)
        return;

    digitalWrite(PinConfig::LASER, value ? HIGH : LOW);
    state.laser = (digitalRead(PinConfig::LASER) == HIGH);
    Logger.info(state.laser ? "LASER ON" : "LASER OFF");
}

bool ActuatorService::getLED() const { return state.led; }
bool ActuatorService::getLASER() const { return state.laser; }
Models::ActuatorState ActuatorService::getState() const { return state; }
