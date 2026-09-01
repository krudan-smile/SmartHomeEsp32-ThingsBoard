# Phase 9 — ThingsBoard Dashboard Control + State Feedback

## Goal

The dashboard controls the ESP32 through RPC, while the visual state is driven only by telemetry returned from the real `ActuatorService` state.

## Telemetry keys

- `led_state` — boolean
- `laser_state` — boolean
- `wifi_connected` — boolean
- `mqtt_connected` — boolean
- `wifi_ip` — string
- `wifi_rssi` — number
- `temperature` — number
- `humidity` — number
- `uptime` — seconds
- `free_heap` — bytes
- `min_free_heap` — bytes
- `mqtt_reconnects` — number
- `wifi_reconnects` — number
- `telemetry_failures` — number
- `rpc_errors` — number
- `restart_count` — number
- `last_reset_reason` — ESP reset reason numeric code

## RPC methods

### LED

Method: `setLED`

ON params:

```json
true
```

OFF params:

```json
false
```

The firmware also accepts:

```json
{"state":true}
```

or:

```json
{"value":true}
```

### LASER

Method: `setLASER`

ON params:

```json
true
```

OFF params:

```json
false
```

## Recommended dashboard layout

```text
+------------------------------------------------+
| SmartHome ESP32                                |
+-------------------------+----------------------+
| LED                     | LASER                |
| State: led_state       | State: laser_state   |
| [ ON / OFF RPC ]        | [ ON / OFF RPC ]     |
+-------------------------+----------------------+
| Connection: wifi_connected / mqtt_connected   |
| IP / RSSI                                      |
+------------------------------------------------+
| Temperature | Humidity | Uptime | Free Heap   |
+------------------------------------------------+
```

## Control rule

Do not bind the displayed ON/OFF state to the button state.

The button sends RPC. The indicator reads `led_state` or `laser_state` from telemetry.

This prevents the dashboard from displaying ON when the ESP32 did not actually reach that state.

## Acceptance test

1. `led_state=false` appears in Latest Telemetry.
2. Send `setLED(true)`.
3. ESP32 log reports `LED ON`.
4. Next telemetry reports `led_state=true`.
5. Dashboard indicator changes to ON.
6. Send `setLED(false)` and verify the reverse path.
7. Repeat the same test for `setLASER`.
8. Reboot ESP32 and verify the dashboard returns to the actual boot state.
