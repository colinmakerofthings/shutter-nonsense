# Pin allocation and block diagram

This document records GPIO choices and the system's electrical structure so they can
feed directly into a later schematic and PCB. Nothing here is a verified wiring design;
see [hardware assumptions and safety](hardware.md) before connecting anything.

The constraints below apply to the **classic ESP32** (ESP32-WROOM-32 / `esp32dev`).
ESP32-S2, -S3, -C3, and -C6 have different pin maps, strapping pins, and ADC
behavior. Revisit this document once the actual board is selected.

## Block diagram

Planned structure; blocks marked *TBD* depend on Milestone 3 decisions.

```mermaid
flowchart LR
    PSU["Power supply (TBD)"] --> FUSE["Fuse / protection (TBD)"]
    FUSE --> DRV["Motor driver (TBD)"]
    FUSE --> REG["3.3 V regulator / dev-board supply"]
    REG --> MCU["ESP32"]
    MCU -- "control + enable" --> DRV
    DRV --> MOT["Actuator (TBD)"]
    MOT -. "position feedback (TBD)" .-> MCU
    ES["End-stops (TBD)"] --> MCU
    BTN["Manual controls (TBD)"] --> MCU
    MCU <-. "ESP-NOW" .-> PEER["Other nodes / gateway"]
    KILL["Hardware disable / E-stop"] --> DRV
```

## ESP32 pin constraints

| Pins | Constraint | Guidance |
| --- | --- | --- |
| GPIO6–11 | Connected to the module's SPI flash. | Never use. |
| GPIO1 (TX0), GPIO3 (RX0) | UART0, used for flashing and serial logging. | Keep free. |
| GPIO0 | Strapping: boot mode (low = download mode). Often wired to the BOOT button. | Avoid; never pull low at reset. |
| GPIO2 | Strapping: must be low or floating to enter download mode. Often an onboard LED. | Avoid for inputs; must not be held high at reset. |
| GPIO5 | Strapping: SDIO timing. Outputs a PWM signal at boot. | Avoid for actuator control. |
| GPIO12 (MTDI) | Strapping: flash voltage. High at reset can select 1.8 V and prevent boot. | Avoid; must be low at reset. |
| GPIO15 (MTDO) | Strapping: boot log output. Outputs a PWM signal at boot. | Avoid for actuator control. |
| GPIO14 | Outputs a PWM signal at boot. | Avoid for actuator control. |
| GPIO34, 35, 36 (VP), 39 (VN) | Input only; no internal pull-up or pull-down. | Inputs only, with external pulls. |
| GPIO16, 17 | Used for PSRAM on WROVER modules. | Avoid if a WROVER module is possible. |
| ADC2 (GPIO0, 2, 4, 12–15, 25–27) | Unavailable while the Wi-Fi radio is active, which includes ESP-NOW. | Use ADC1 (GPIO32–39) for analog inputs. |

General-purpose pins without boot-time side effects on WROOM modules: GPIO4, 13,
16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 32, 33.

Electrical notes:

- GPIO logic is 3.3 V and not 5 V tolerant. Level-shift or isolate higher-voltage signals.
- Keep GPIO current low (a few mA); drive loads through transistors or the driver.
- GPIO states are undefined during reset and boot. Give the motor driver enable line an
  external pull to its *disabled* state so the actuator cannot move before the firmware
  configures the pin.
- Input pins wired to end-stops or buttons should use external pulls and, for long
  cable runs, filtering or protection against noise and ESD.

## Allocation

Assignments are provisional until hardware is selected. Update this table and the
firmware configuration together.

| Function | GPIO | Direction | Notes |
| --- | --- | --- | --- |
| Serial TX / RX | 1 / 3 | Out / In | UART0; reserved for flashing and logging. |
| Driver enable | TBD | Out | External pull to disabled state required. |
| Driver control (step/dir, PWM, or IN1/IN2) | TBD | Out | Depends on driver topology. |
| Driver fault | TBD | In | If the driver provides one. |
| End-stop (open) | TBD | In | External pull; define fail-safe level. |
| End-stop (closed) | TBD | In | External pull; define fail-safe level. |
| Position feedback | TBD | In | ADC1 only if analog; encoder pins if digital. |
| Manual control buttons | TBD | In | External pulls; debounce in firmware. |
| Status LED | TBD | Out | Avoid GPIO2 if it conflicts with boot. |

## Open questions

- Which ESP32 variant and module (WROOM vs WROVER) will be used?
- Does the driver need a fault input, current sensing, or a brake signal?
- What logic level means "safe" for each end-stop if a wire breaks?
- Is any hardware disable independent of the ESP32 entirely?
