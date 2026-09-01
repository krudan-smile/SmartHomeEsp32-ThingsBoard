# Phase 10 — Production Hardening + Production Error Recovery

## Implemented

### 1. MQTT recovery

- Single MQTT connection path.
- Consistent client ID.
- ThingsBoard RPC subscription restored after every reconnect.
- Last-Will-and-Testament publishes `device_status=offline`.
- Successful connection publishes retained `device_status=online`.
- MQTT reconnect counter exposed in telemetry.
- MQTT error state retained for diagnostics.
- Payload size is checked before publish.

### 2. Wi-Fi recovery

- Non-blocking reconnect loop after initial WiFiManager setup.
- Reconnect counter no longer increments on every loop iteration.
- Network status is refreshed without corrupting statistics.
- IP, SSID and RSSI remain available in telemetry.

### 3. RPC validation

- `setLED` and `setLASER` require a boolean parameter.
- Invalid parameters are rejected instead of silently becoming `false`.
- Hardware state is read back after a write.
- RPC response reports the actual state.
- Unknown RPC methods are rejected.

### 4. Actuator safety

- LED and LASER are forced LOW during initialization.
- Software state is synchronized with the boot hardware state.
- Duplicate commands do not cause unnecessary GPIO writes.

### 5. Watchdog

A task watchdog is enabled with a 30-second timeout.

The main loop feeds the watchdog continuously. A deadlocked firmware process will therefore be reset by the ESP32 watchdog.

### 6. Recovery escalation

If Wi-Fi remains unavailable for 10 minutes, the recovery service requests a restart.

If MQTT remains unavailable for 10 minutes while the network is otherwise available, the recovery service requests a restart.

A restart cooldown prevents repeated restart requests from being generated in the same runtime window.

### 7. Persistent restart diagnostics

NVS namespace `recovery` stores:

- `restart_count`
- `boot_failures`
- `error_count`

A boot is considered stable after 60 seconds. Stable boots clear the boot-failure counter.

### 8. Reset reason

The firmware records the ESP32 reset reason and exposes its numeric code through `last_reset_reason` telemetry.

### 9. Heap monitoring

The firmware records both:

- `free_heap`
- `min_free_heap`

This makes long-running memory degradation visible in ThingsBoard.

### 10. Telemetry failure visibility

Failed telemetry transmissions increment `telemetry_failures` and are reported on subsequent successful telemetry cycles.

### 11. Logging

Logs now contain:

```text
[millis] [LEVEL] message
```

Default production level is INFO. DEBUG telemetry JSON is compile-time controlled.

## Recommended production policy

For production builds, set:

```text
DEBUG_TELEMETRY=0
```

Keep INFO/WARNING/ERROR logs enabled.

## Important operational rule

Do not use automatic reboot as the first response to a transient network failure. The firmware first attempts Wi-Fi/MQTT reconnect. Restart is the final recovery action after a sustained failure timeout.

## Acceptance test

### MQTT

- Stop Mosquitto/ThingsBoard MQTT.
- Verify MQTT reconnect attempts continue.
- Restore MQTT.
- Verify RPC subscription is restored.
- Verify telemetry resumes.

### Wi-Fi

- Disconnect AP.
- Verify Wi-Fi reconnect attempts.
- Restore AP.
- Verify MQTT reconnects automatically.

### RPC

- Send valid boolean RPC.
- Send malformed RPC such as `{"method":"setLED","params":"abc"}`.
- Verify malformed command is rejected.

### Watchdog

Test watchdog recovery only on a controlled bench unit. Never force a watchdog reset on a production device without a recovery plan.

### Power cycle

- Power cycle the ESP32.
- Verify reset reason is reported.
- Verify actuator outputs boot OFF.
- Verify telemetry resumes.

### Long-run test

Run continuously for at least 24 hours and monitor:

- `free_heap`
- `min_free_heap`
- `mqtt_reconnects`
- `wifi_reconnects`
- `telemetry_failures`
- `rpc_errors`
- `restart_count`
