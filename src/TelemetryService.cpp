#include "services/TelemetryService.h"

#include <ArduinoJson.h>
#include "services/LoggerService.h"
#include "config/SystemConfig.h"

TelemetryService::TelemetryService(ThingsBoardService& thingsBoard)
    : thingsBoardService(thingsBoard)
{
}

bool TelemetryService::begin()
{
    Logger.info("Telemetry Service Started");
    return true;
}

bool TelemetryService::sendState(const Models::ActuatorState& state)
{
    JsonDocument doc;
    doc["led_state"] = state.led;
    doc["laser_state"] = state.laser;
    doc["uptime"] = millis() / 1000UL;

    String json;
    serializeJson(doc, json);

#if defined(DEBUG_TELEMETRY) && DEBUG_TELEMETRY
    Serial.print("[DEBUG] State Telemetry JSON: ");
    Serial.println(json);
#endif

    return thingsBoardService.sendTelemetry(json.c_str());
}

bool TelemetryService::send(const Models::TelemetryPayload& payload)
{
    String json = buildJson(payload);
    if (json.isEmpty())
    {
        Logger.error("Telemetry JSON empty");
        return false;
    }

    char buffer[64];
    snprintf(buffer, sizeof(buffer), "Telemetry JSON size: %u", json.length());
    Logger.info(buffer);

#if defined(DEBUG_TELEMETRY) && DEBUG_TELEMETRY
    Serial.print("[DEBUG] Telemetry JSON: ");
    Serial.println(json);
#endif

    return thingsBoardService.sendTelemetry(json.c_str());
}

String TelemetryService::buildJson(const Models::TelemetryPayload& payload)
{
    JsonDocument doc;

    doc["device_id"] = payload.device.deviceId;
    doc["device_name"] = payload.device.deviceName;
    doc["hardware"] = payload.device.hardware;
    doc["firmware"] = payload.device.firmwareVersion;
    doc["project"] = payload.device.projectCode;

    doc["uptime"] = payload.uptime;

    doc["wifi_connected"] = payload.network.wifiConnected;
    doc["wifi_ip"] = payload.network.ip;
    doc["wifi_rssi"] = payload.network.rssi;

    doc["free_heap"] = payload.health.freeHeap;
    doc["min_free_heap"] = payload.health.minFreeHeap;
    doc["mqtt_connected"] = payload.health.mqtt;
    doc["wifi_connected"] = payload.health.wifi;
    doc["mqtt_reconnects"] = payload.health.mqttReconnects;
    doc["wifi_reconnects"] = payload.health.wifiReconnects;
    doc["telemetry_failures"] = payload.health.telemetryFailures;
    doc["rpc_errors"] = payload.health.rpcErrors;
    doc["restart_count"] = payload.health.restartCount;
    doc["last_reset_reason"] = payload.health.lastResetReason;

    doc["temperature"] = payload.sensors.temperature;
    doc["humidity"] = payload.sensors.humidity;

    doc["led_state"] = payload.actuators.led;
    doc["laser_state"] = payload.actuators.laser;

    String output;
    serializeJson(doc, output);
    return output;
}
