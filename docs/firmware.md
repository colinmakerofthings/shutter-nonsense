# Firmware development

## Environment

- PlatformIO Core 6.x or newer.
- PlatformIO Espressif 32 platform and the Arduino framework (installed by PlatformIO).
- A supported ESP32 development board; the starter environment uses the generic
  `esp32dev` board definition.

## Build and upload

```sh
pio run
pio run --target upload
pio device monitor
```

Set the upload port in a local `platformio.ini` override or pass it to the command as
appropriate for the host. Change the `board` value in `platformio.ini` to the exact
PlatformIO board ID once hardware is chosen. Do not commit credentials or local port
settings.

## Coding approach

- Keep hardware-specific code behind interfaces and centralize eventual pin/driver
  configuration.
- Prefer short, non-blocking state-machine updates over delays in control paths.
- Validate all external input before it can affect motion.
- Log useful state transitions and failures without logging secrets.
- Add focused native/unit tests for protocol validation and controller logic as those
  modules are introduced.

The current firmware only starts serial logging. No ESP-NOW, actuator, calibration, or
Home Assistant functionality is implemented yet.
