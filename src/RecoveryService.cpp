#include "services/RecoveryService.h"

#include <Preferences.h>
#include <esp_system.h>
#include <esp_task_wdt.h>
#include <Arduino.h>

#include "config/RecoveryConfig.h"
#include "services/LoggerService.h"

RecoveryService Recovery;

static const char* resetReasonName(esp_reset_reason_t reason)
{
    switch (reason)
    {
        case ESP_RST_POWERON: return "POWERON";
        case ESP_RST_EXT: return "EXTERNAL";
        case ESP_RST_SW: return "SOFTWARE";
        case ESP_RST_PANIC: return "PANIC";
        case ESP_RST_INT_WDT: return "INT_WDT";
        case ESP_RST_TASK_WDT: return "TASK_WDT";
        case ESP_RST_WDT: return "WDT";
        case ESP_RST_DEEPSLEEP: return "DEEPSLEEP";
        case ESP_RST_BROWNOUT: return "BROWNOUT";
        default: return "UNKNOWN";
    }
}

bool RecoveryService::isUnexpectedReset(esp_reset_reason_t reason) const
{
    switch (reason)
    {
        case ESP_RST_PANIC:
        case ESP_RST_INT_WDT:
        case ESP_RST_TASK_WDT:
        case ESP_RST_WDT:
        case ESP_RST_BROWNOUT:
            return true;
        default:
            return false;
    }
}

bool RecoveryService::begin()
{
    bootTime_ = millis();
    lastResetReason_ = static_cast<uint32_t>(esp_reset_reason());

    const esp_reset_reason_t reason = static_cast<esp_reset_reason_t>(lastResetReason_);

    Preferences prefs;
    const bool prefsReady = prefs.begin("recovery", false);

    uint8_t bootFailures = 0;
    if (prefsReady)
    {
        restartCount_ = prefs.getUInt("restart_count", 0);
        bootFailures = prefs.getUChar("boot_failures", 0);
        lastErrorCount_ = prefs.getUInt("error_count", 0);

        // Count abnormal resets at boot time. Do not count normal power-on,
        // external reset, software recovery restart, or deep-sleep wake as
        // unexpected restarts. requestRestart() already persists its own
        // counter before calling ESP.restart().
        if (isUnexpectedReset(reason) && reason != ESP_RST_SW)
        {
            if (restartCount_ < UINT32_MAX)
                ++restartCount_;

            prefs.putUInt("restart_count", restartCount_);
            Logger.warning("Unexpected reset counted");
        }

        // Track boots that have not yet reached the stable threshold.
        // Saturate instead of wrapping 255 -> 0.
        if (bootFailures < UINT8_MAX)
            ++bootFailures;
        prefs.putUChar("boot_failures", bootFailures);
        prefs.end();
    }
    else
    {
        Logger.error("Recovery NVS open failed");
    }

    char msg[96];
    snprintf(msg, sizeof(msg), "Reset reason: %s", resetReasonName(reason));
    Logger.info(msg);

#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
    esp_task_wdt_config_t config;
    config.timeout_ms = RecoveryConfig::WATCHDOG_TIMEOUT_SEC * 1000;
    config.idle_core_mask = 0;
    config.trigger_panic = true;
    esp_err_t err = esp_task_wdt_init(&config);
    if (err == ESP_OK || err == ESP_ERR_INVALID_STATE)
    {
        esp_task_wdt_add(nullptr);
        watchdogStarted_ = true;
    }
#else
    esp_task_wdt_init(RecoveryConfig::WATCHDOG_TIMEOUT_SEC, true);
    esp_task_wdt_add(nullptr);
    watchdogStarted_ = true;
#endif

    if (bootFailures >= RecoveryConfig::MAX_BOOT_FAILURES)
    {
        Logger.warning("Repeated boot failures detected; recovery policy active");
    }

    return true;
}

void RecoveryService::loop(bool wifiConnected, bool mqttConnected)
{
    feedWatchdog();
    const uint32_t now = millis();

    if (wifiConnected)
        wifiDownSince_ = 0;
    else if (wifiDownSince_ == 0)
        wifiDownSince_ = now;

    if (mqttConnected)
        mqttDownSince_ = 0;
    else if (mqttDownSince_ == 0)
        mqttDownSince_ = now;

    if (!stableRecorded_ && now - bootTime_ >= RecoveryConfig::BOOT_STABLE_TIME_MS)
    {
        clearBootFailureState();
        stableRecorded_ = true;
    }

    if (restartPending_)
        return;

    if (wifiDownSince_ != 0 && now - wifiDownSince_ >= RecoveryConfig::WIFI_RECOVERY_TIMEOUT_MS)
    {
        requestRestart("WiFi recovery timeout");
        return;
    }

    if (mqttDownSince_ != 0 && now - mqttDownSince_ >= RecoveryConfig::MQTT_RECOVERY_TIMEOUT_MS)
    {
        requestRestart("MQTT recovery timeout");
    }
}

void RecoveryService::feedWatchdog()
{
    if (watchdogStarted_)
        esp_task_wdt_reset();
}

void RecoveryService::requestRestart(const char* reason)
{
    const uint32_t now = millis();
    if (lastRestart_ != 0 && now - lastRestart_ < RecoveryConfig::RESTART_COOLDOWN_MS)
        return;

    restartPending_ = true;
    lastRestart_ = now;
    restartCount_++;
    lastErrorCount_++;

    Preferences prefs;
    prefs.begin("recovery", false);
    prefs.putUInt("restart_count", restartCount_);
    prefs.putUInt("error_count", lastErrorCount_);
    uint8_t failures = prefs.getUChar("boot_failures", 0);
    prefs.putUChar("boot_failures", static_cast<uint8_t>(failures + 1));
    prefs.end();

    Logger.error(reason);
    Logger.warning("Restarting ESP32 for recovery");
    delay(250);
    ESP.restart();
}

void RecoveryService::persistBootState()
{
    Preferences prefs;
    prefs.begin("recovery", false);
    uint8_t failures = prefs.getUChar("boot_failures", 0);
    prefs.putUChar("boot_failures", static_cast<uint8_t>(failures + 1));
    prefs.end();
}

void RecoveryService::clearBootFailureState()
{
    Preferences prefs;
    prefs.begin("recovery", false);
    prefs.putUChar("boot_failures", 0);
    prefs.end();
    Logger.info("Boot marked stable");
}

uint32_t RecoveryService::getRestartCount() const { return restartCount_; }
uint32_t RecoveryService::getLastResetReason() const { return lastResetReason_; }
uint32_t RecoveryService::getLastErrorCount() const { return lastErrorCount_; }
bool RecoveryService::isRestartPending() const { return restartPending_; }
