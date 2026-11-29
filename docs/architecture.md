# Architecture

## Current foundation

The firmware is a PlatformIO Arduino project for an ESP32-class board. `src/main.cpp`
contains only startup diagnostics. `include/shutter/actuator.h` defines a hardware-neutral
positioning interface; it does not select or drive a motor, driver, sensor, or pin.

Planned application layers:

1. **Controller** owns operating mode, requested target, limits, and fault state.
2. **Actuator** implements the hardware-neutral interface and owns its non-blocking
   movement state machine and safe-stop behavior.
3. **Transport** implements ESP-NOW packet transport and acknowledgements without
   knowing actuator details.
4. **Protocol** validates versioned, bounded messages and routes accepted commands.
5. **Home Assistant bridge** exposes commands and reported state through the selected
   integration.
6. **Automation** computes requested positions from configured schedules or optional
   sensor inputs; it does not bypass controller limits.

Each layer should report errors explicitly. Incoming commands must be checked for
protocol version, message type, length, sender authorization/pairing, and valid values.
Loss of communication must not cause continued or unexpected motion.

## Communication direction

ESP-NOW is the planned device-to-device link, but pairing, peer roles, channel selection,
acknowledgements, retries, duplicate suppression, and timeout policy remain undecided.
Messages should include a protocol version, message type, sequence identifier, and
bounded payload. Define serialization explicitly rather than transmitting compiler-
dependent C++ object layouts.

## Control and safety

Represent targets as normalized positions (0–1000 permille) at the abstract boundary.
The eventual hardware implementation must translate those values to its calibrated
limits. Until reliable position feedback or a validated calibration strategy exists,
position reporting must not imply measured position. Stopping, limits, and fault
handling belong below automation and must remain effective in every operating mode.

No mains wiring, motor driver, actuator, pin assignment, or fail-safe mechanics have
been selected. See [hardware assumptions](hardware.md).
