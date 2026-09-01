#ifndef COMMAND_ROUTER_H
#define COMMAND_ROUTER_H

#include <ArduinoJson.h>
#include "services/ActuatorService.h"

class CommandRouter
{
public:
    using StateChangeCallback = void (*)(const Models::ActuatorState& state);

    explicit CommandRouter(ActuatorService& actuator);
    bool handle(const char* method, JsonVariant params, JsonDocument& response);
    void setStateChangeCallback(StateChangeCallback callback);

private:
    ActuatorService& actuatorService;
    StateChangeCallback stateChangeCallback = nullptr;
};

#endif
