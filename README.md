# Shutter Nonsense

**Automating the utterly unnecessary.**

Shutter Nonsense is an open-source DIY project to adjust plantation-shutter louvres
automatically or from Home Assistant. The initial scope is **louvre tilt only**; opening
or closing the window covering itself is not part of the assumed design.

> **Experimental project — safety disclaimer:** This project is an early firmware and
> documentation foundation, not a finished or certified shutter controller. Builders
> are responsible for ensuring their motorized mechanisms, power systems, wiring, and
> installations are electrically and mechanically safe. A motor can cause injury or
> damage. Do not connect an actuator until its driver, limits, stopping behavior, and
> installation have been independently assessed.

## Objectives

- Provide manual and automatic louvre positioning with Home Assistant control.
- Use ESP32 devices and ESP-NOW for planned device-to-device communication.
- Keep controller, transport, actuator, and automation logic modular.
- Make hardware decisions explicit rather than assuming a particular motor or driver.
- Keep the design affordable and practical for DIY builders without compromising safety.

## Status and features

**Implemented:** PlatformIO Arduino project foundation, serial startup logging,
hardware-neutral actuator interface, initial architecture/hardware guidance, and CI
firmware compilation.

**Planned, not yet implemented:** ESP-NOW pairing/protocol, actuator movement and
calibration, Home Assistant entities, automation, and sensor support. No hardware
configuration has been selected or validated.

## Hardware

| Component | Status |
| --- | --- |
| ESP32 board | Required; exact model undecided. Starter build uses the generic PlatformIO `esp32dev` definition. |
| Motor/actuator and driver | Required for movement; type and ratings undecided. |
| Position feedback/end stops | Strategy undecided; required for trustworthy position and safe travel. |
| Power supply, protection, enclosure | Must be selected for the chosen actuator and installation. |
| Home Assistant connectivity | Recommended MQTT gateway; network topology undecided. |

Review [hardware assumptions and safety](docs/hardware.md) before selecting parts. GPIO
constraints and provisional assignments are in [pin allocation](docs/pin-allocation.md).

## Software requirements

- PlatformIO Core 6.x or newer.
- Python 3 for PlatformIO installation.
- An ESP32 board supported by the PlatformIO Espressif 32 platform.

The project currently has no additional firmware library dependencies.

## Build and upload

Install PlatformIO Core, open this folder, then run:

```sh
pio run
pio run --target upload
pio device monitor
```

The starter configuration targets `esp32dev` for buildability, not as a final hardware
decision. Change the `board` in `platformio.ini` to match the board you actually select.
Configure upload ports locally and keep Wi-Fi, MQTT, and other credentials out of source
control. The firmware currently prints startup information only.

## Home Assistant

The initial recommendation is MQTT discovery through an always-powered gateway that
bridges ESP-NOW to MQTT. This avoids assuming simultaneous ESP-NOW/Wi-Fi behavior on
every actuator node. MQTT needs a broker and gateway network connection; ESPHome may
offer a more integrated experience but custom ESP-NOW and safety control would require
more coupling. See [Home Assistant architecture and trade-offs](docs/home-assistant.md).
No integration is implemented yet.

## Architecture

The planned layers are a controller/state manager, an actuator abstraction and
hardware adapter, an ESP-NOW transport and versioned protocol, a Home Assistant bridge,
and automation inputs. The initial `Actuator` interface uses normalized 0–1000
positions; no driver or position measurement is assumed. See
[architecture](docs/architecture.md) and [firmware development](docs/firmware.md).

## Roadmap

1. Foundation — project setup and CI (starter implementation complete; actual board build remains).
2. Communication — pairing, protocol, acknowledgements, and status.
3. Motor control — hardware selection, limits, calibration, stop, and faults.
4. Custom PCB — schematic, layout, and bring-up from the validated prototype.
5. Home Assistant — gateway, entities, commands, and state reporting.
6. Automation — modes, schedules, and optional sensors.

Details and acceptance work are tracked in the [development roadmap](docs/development-roadmap.md).

## Contributing

Issues and pull requests are welcome. Read [CONTRIBUTING.md](CONTRIBUTING.md), use the
issue templates, and include build or test results. Hardware contributions should
identify exact parts and clearly state electrical and mechanical assumptions. Never
include credentials, private data, or unsafe wiring instructions presented as verified
design.

## License

This project is released under the [MIT License](LICENSE).
