# SmartHomeESP32 — Production Hardening Release Candidate

This package is based on the working SmartHomeESP32 project and adds Phase 9 dashboard integration guidance and Phase 10 production hardening/error recovery.

## Existing working features preserved

- ESP32 + PlatformIO
- Wi-FiManager
- MQTT / Mosquitto port 1883
- ThingsBoard CE
- RPC `setLED` / `getLED`
- RPC `setLASER` / `getLASER`
- Boolean RPC parameters
- 30-second telemetry
- `led_state` / `laser_state` synchronization

## New production features

- Robust MQTT reconnect and RPC re-subscription
- MQTT LWT online/offline state
- Wi-Fi reconnect statistics
- Strict RPC parameter validation
- Actuator write/read-back verification
- Watchdog recovery
- Persistent restart/boot-failure diagnostics
- Wi-Fi/MQTT sustained-failure recovery
- Heap minimum monitoring
- Telemetry/RPC error counters
- Production-oriented logging
- ThingsBoard Phase 9 dashboard specification

## Important

The supplied project did not contain an exported ThingsBoard dashboard JSON. Therefore Phase 9 is delivered as an exact dashboard implementation specification in `docs/PHASE9_THINGSBOARD_DASHBOARD.md` rather than inventing an untested dashboard export.

Before field deployment, run `docs/PRODUCTION_TEST_PLAN.md` and perform a 24-hour soak test.
