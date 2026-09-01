# SmartHomeESP32 Production Test Plan

## Build

```bash
pio run
pio run -t upload
pio device monitor
```

## Functional

- [ ] Wi-Fi connects.
- [ ] MQTT connects.
- [ ] ThingsBoard receives telemetry.
- [ ] `setLED(true)` turns LED ON.
- [ ] `setLED(false)` turns LED OFF.
- [ ] `getLED` returns actual state.
- [ ] `setLASER(true)` turns LASER ON.
- [ ] `setLASER(false)` turns LASER OFF.
- [ ] `getLASER` returns actual state.
- [ ] `led_state` matches actual LED.
- [ ] `laser_state` matches actual LASER.

## Recovery

- [ ] MQTT outage recovery.
- [ ] Wi-Fi outage recovery.
- [ ] RPC malformed payload rejection.
- [ ] Telemetry failure counter increments.
- [ ] Watchdog reset test on bench.
- [ ] Power-cycle reset reason.
- [ ] 24-hour soak test.

## ThingsBoard

- [ ] Latest Telemetry contains `led_state`.
- [ ] Latest Telemetry contains `laser_state`.
- [ ] LED dashboard indicator is telemetry-driven.
- [ ] LASER dashboard indicator is telemetry-driven.
- [ ] RPC buttons use `setLED` and `setLASER`.
