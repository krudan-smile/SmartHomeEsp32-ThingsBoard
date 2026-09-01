#include "services/CommandRouter.h"
#include "services/LoggerService.h"

CommandRouter::CommandRouter(ActuatorService& actuator)
    : actuatorService(actuator)
{
}

static bool readBooleanParam(JsonVariant params, bool& value)
{
    if (params.is<bool>())
    {
        value = params.as<bool>();
        return true;
    }

    if (!params.is<JsonObject>())
        return false;

    if (params["state"].is<bool>())
    {
        value = params["state"].as<bool>();
        return true;
    }

    if (params["value"].is<bool>())
    {
        value = params["value"].as<bool>();
        return true;
    }

    return false;
}

void CommandRouter::setStateChangeCallback(StateChangeCallback callback)
{
    stateChangeCallback = callback;
}

bool CommandRouter::handle(const char* method, JsonVariant params, JsonDocument& response)
{
    if (method == nullptr)
    {
        response["success"] = false;
        response["error"] = "Missing method";
        return false;
    }

    Logger.info(method);

    if (strcmp(method, "setLED") == 0)
    {
        bool requested = false;
        if (!readBooleanParam(params, requested))
        {
            response["success"] = false;
            response["command"] = "setLED";
            response["error"] = "params must be boolean or contain boolean state/value";
            Logger.error("Invalid setLED params");
            return false;
        }

        const bool previous = actuatorService.getLED();
        actuatorService.setLED(requested);
        const bool actual = actuatorService.getLED();
        if (actual != previous && stateChangeCallback != nullptr)
            stateChangeCallback(actuatorService.getState());
        response["success"] = (actual == requested);
        response["command"] = "setLED";
        response["state"] = actual;
        if (actual != requested)
            response["error"] = "Actuator state verification failed";
        return actual == requested;
    }

    if (strcmp(method, "setLASER") == 0)
    {
        bool requested = false;
        if (!readBooleanParam(params, requested))
        {
            response["success"] = false;
            response["command"] = "setLASER";
            response["error"] = "params must be boolean or contain boolean state/value";
            Logger.error("Invalid setLASER params");
            return false;
        }

        const bool previous = actuatorService.getLASER();
        actuatorService.setLASER(requested);
        const bool actual = actuatorService.getLASER();
        if (actual != previous && stateChangeCallback != nullptr)
            stateChangeCallback(actuatorService.getState());
        response["success"] = (actual == requested);
        response["command"] = "setLASER";
        response["state"] = actual;
        if (actual != requested)
            response["error"] = "Actuator state verification failed";
        return actual == requested;
    }

    if (strcmp(method, "getLED") == 0)
    {
        response["success"] = true;
        response["command"] = "getLED";
        response["state"] = actuatorService.getLED();
        return true;
    }

    if (strcmp(method, "getLASER") == 0)
    {
        response["success"] = true;
        response["command"] = "getLASER";
        response["state"] = actuatorService.getLASER();
        return true;
    }

    response["success"] = false;
    response["error"] = "Unknown RPC method";
    Logger.error("Unknown RPC method");
    return false;
}
