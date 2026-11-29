# Hardware assumptions and decisions

Hardware is intentionally unspecified. Do not connect a motor based on this project
foundation: it contains no motor-control implementation or verified wiring design.

## Decisions required before motor work

- Exact ESP32 module/board and its ESP-NOW/Wi-Fi coexistence requirements.
- Whether a device directly drives an actuator or delegates to a separate node.
- Shutter geometry, louvre travel, force, speed, backlash, and acceptable noise.
- Actuator type and whether it provides position feedback.
- Driver topology, current/voltage ratings, stall behavior, braking/coasting behavior,
  thermal limits, and independent hardware disable capability.
- Power source, fusing, wiring gauge, enclosure, strain relief, and grounding.
- End-stop strategy and what a safe state means for the chosen mechanism.
- Manual override and how it behaves during power loss or a controller fault.

## Safety considerations

- Keep actuator power disconnected during assembly, wiring changes, and initial tests.
- Never power a motor directly from an ESP32 GPIO or its 3.3 V rail.
- Size the driver and supply for startup/stall current, not just nominal running current.
- Provide suitable over-current protection and an accessible way to remove actuator power.
- Prevent pinching, crushing, over-travel, and damage to shutters or window hardware.
- Test limits and emergency stopping with a low-energy setup before normal operation.
- Do not rely on software alone for protection from a hazardous mechanical failure.
- Keep mains-voltage equipment out of scope unless designed and installed by a qualified
  person in accordance with local electrical rules.

This is engineering guidance, not a certified electrical or mechanical design. Builders
are responsible for evaluating their own installation.
