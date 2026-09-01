#include <Arduino.h>

#include "config/SystemConfig.h"
#include "config/VersionConfig.h"
#include "config/DeviceConfig.h"
#include "services/WiFiService.h"
#include "services/MQTTService.h"
#include "services/ThingsBoardService.h"
#include "services/TelemetryService.h"
#include "services/LoggerService.h"
#include "services/SensorService.h"
#include "services/ActuatorService.h"
#include "services/CommandRouter.h"
#include "services/ConfigService.h"
#include "services/RecoveryService.h"
#include "models/TelemetryPayload.h"

WiFiService wifi;
MQTTService mqtt(wifi);
ActuatorService actuatorService;
CommandRouter commandRouter(actuatorService);
ThingsBoardService thingsBoard(mqtt);
TelemetryService telemetry(thingsBoard);
SensorService sensor;

volatile bool stateTelemetryPending = false;
Models::ActuatorState pendingActuatorState;

static void onActuatorStateChanged(const Models::ActuatorState& state)
{
    pendingActuatorState = state;
    stateTelemetryPending = true;
}

uint32_t lastTelemetry = 0;
uint32_t telemetryCounter = 0;
uint32_t telemetryFailures = 0;
uint32_t minFreeHeap = UINT32_MAX;

static void buildAndSendTelemetry()
{
    Models::TelemetryPayload payload;

    payload.device = DeviceInfoConfig::getDeviceInfo();
    payload.uptime = millis() / 1000UL;
    payload.network = wifi.getStatus();
    payload.health.freeHeap = ESP.getFreeHeap();
    payload.health.minFreeHeap = minFreeHeap;
    payload.health.mqtt = mqtt.isConnected();
    payload.health.wifi = wifi.isConnected();
    payload.health.mqttReconnects = mqtt.getReconnectCount();
    payload.health.wifiReconnects = wifi.getReconnectCount();
    payload.health.telemetryFailures = telemetryFailures;
    payload.health.rpcErrors = mqtt.getRpcErrorCount();
    payload.health.restartCount = Recovery.getRestartCount();
    payload.health.lastResetReason = Recovery.getLastResetReason();
    payload.sensors = sensor.getData();
    payload.actuators = actuatorService.getState();

    if (!telemetry.send(payload))
    {
        telemetryFailures++;
        Logger.error("Telemetry Failed");
    }
    else
    {
        Logger.info("Telemetry Sent");
    }
}

void setup()
{
    Logger.begin(SystemConfig::SERIAL_BAUD);
#if defined(LOG_LEVEL)
    Logger.setLevel(static_cast<LogLevel>(LOG_LEVEL));
#else
    Logger.setLevel(SystemConfig::DEBUG ? LogLevel::DEBUG : LogLevel::INFO);
#endif

    Logger.info("SmartHomeESP32 Starting...");

    Recovery.begin();

    if (!Config.begin())
        Logger.error("Config Init Failed");

    actuatorService.begin();
    sensor.begin();

    if (!wifi.begin())
        Logger.warning("WiFi startup incomplete; recovery loop remains active");

    mqtt.begin();
    mqtt.setCommandRouter(commandRouter);
    commandRouter.setStateChangeCallback(onActuatorStateChanged);

    thingsBoard.begin();
    telemetry.begin();

    minFreeHeap = ESP.getFreeHeap();
    lastTelemetry = millis();

    Logger.info("System Ready");
}

void loop()
{
    const uint32_t now = millis();
    const uint32_t heap = ESP.getFreeHeap();

    if (heap < minFreeHeap)
        minFreeHeap = heap;

    wifi.loop();
    mqtt.loop();

    if (stateTelemetryPending && mqtt.isConnected())
    {
        if (telemetry.sendState(pendingActuatorState))
            stateTelemetryPending = false;
    }

    thingsBoard.loop();
    sensor.loop();

    Recovery.loop(wifi.isConnected(), mqtt.isConnected());

    uint32_t interval = Config.get().telemetryInterval;
    if (interval == 0)
        interval = 30000;

    if (now - lastTelemetry >= interval)
    {
        lastTelemetry = now;
        telemetryCounter++;

        char msg[96];
        snprintf(msg, sizeof(msg), "Telemetry call #%lu at %lu ms",
                 static_cast<unsigned long>(telemetryCounter),
                 static_cast<unsigned long>(now));
        Logger.info(msg);

        buildAndSendTelemetry();
    }

    Recovery.feedWatchdog();
    yield();
}
