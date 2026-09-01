# SmartHomeESP32 – Recovery Restart Counter Fix

## Problem fixed
`restart_count` was loaded from NVS but was never incremented when the ESP32 rebooted because of a watchdog/panic/brownout reset. Therefore a `TASK_WDT` reboot could still report `restart_count: 0`.

## Behavior after this patch
- POWERON / EXTERNAL / SOFTWARE / DEEPSLEEP: do not increment `restart_count`.
- TASK_WDT / INT_WDT / WDT / PANIC / BROWNOUT: increment `restart_count` once during boot and persist it in NVS.
- `requestRestart()` continues to increment and persist the counter before an intentional `ESP.restart()`; the subsequent SOFTWARE reset is deliberately not counted a second time.
- Counter saturates at `UINT32_MAX`.
- `boot_failures` saturates at 255 instead of wrapping.

## Expected watchdog test
Starting from `restart_count = 0`:

1. Trigger controlled TASK_WDT.
2. After reboot, expect:
   - `Reset reason: TASK_WDT`
   - `Unexpected reset counted`
   - telemetry `restart_count: 1`
3. Trigger TASK_WDT again.
4. Expect telemetry `restart_count: 2`.
5. Power cycle normally.
6. Expect `restart_count` to remain `2`.

## Build note
The source was patched from the supplied ZIP. PlatformIO CLI was not available in the packaging environment, so a local `pio run` compile could not be executed here. Build with your normal PlatformIO environment before flashing.
