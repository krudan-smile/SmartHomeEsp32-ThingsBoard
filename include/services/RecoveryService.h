#ifndef RECOVERY_SERVICE_H
#define RECOVERY_SERVICE_H

#include <Arduino.h>
#include <esp_system.h>

class RecoveryService
{
public:
    bool begin();
    void loop(bool wifiConnected, bool mqttConnected);
    void feedWatchdog();
    void requestRestart(const char* reason);

    uint32_t getRestartCount() const;
    uint32_t getLastResetReason() const;
    uint32_t getLastErrorCount() const;
    bool isRestartPending() const;

private:
    uint32_t bootTime_ = 0;
    uint32_t wifiDownSince_ = 0;
    uint32_t mqttDownSince_ = 0;
    uint32_t lastRestart_ = 0;
    uint32_t restartCount_ = 0;
    uint32_t lastResetReason_ = 0;
    uint32_t lastErrorCount_ = 0;
    bool restartPending_ = false;
    bool watchdogStarted_ = false;
    bool stableRecorded_ = false;

    void persistBootState();
    void clearBootFailureState();
    bool isUnexpectedReset(esp_reset_reason_t reason) const;
};

extern RecoveryService Recovery;

#endif
