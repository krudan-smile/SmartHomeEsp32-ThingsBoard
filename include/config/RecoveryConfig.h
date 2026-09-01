#ifndef RECOVERY_CONFIG_H
#define RECOVERY_CONFIG_H

#include <Arduino.h>

namespace RecoveryConfig
{
constexpr uint32_t WATCHDOG_TIMEOUT_SEC = 30;
constexpr uint32_t WIFI_RECOVERY_TIMEOUT_MS = 10UL * 60UL * 1000UL;
constexpr uint32_t MQTT_RECOVERY_TIMEOUT_MS = 10UL * 60UL * 1000UL;
constexpr uint32_t RESTART_COOLDOWN_MS = 5UL * 60UL * 1000UL;
constexpr uint8_t MAX_BOOT_FAILURES = 3;
constexpr uint32_t BOOT_STABLE_TIME_MS = 60UL * 1000UL;
}

#endif
