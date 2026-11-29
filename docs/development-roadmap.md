# Development roadmap

Milestones are ordered; later work depends on decisions and validation from earlier
stages. This roadmap describes planned work, not implemented functionality.

## Milestone 1 — Project foundation

- [x] Repository documentation, templates, and PlatformIO project.
- [x] Configurable board selection with a generic ESP32 starter environment.
- [x] Minimal serial-logging firmware entry point.
- [x] CI firmware compilation workflow.
- [ ] Select and build-test against the actual ESP32 board.

## Milestone 2 — Communication

- [ ] Choose controller/node roles and discovery or secure pairing strategy.
- [ ] Define versioned, explicitly serialized message types and validation rules.
- [ ] Add ESP-NOW initialization, acknowledgements, retry/duplicate policy, and timeouts.
- [ ] Report peer and communication status without coupling transport to motion logic.

## Milestone 3 — Motor control

- [ ] Select actuator, driver, feedback, power, and mechanical safety strategy.
- [ ] Implement a non-blocking driver adapter and controlled positioning.
- [ ] Add configurable limits and calibration with validated persistence.
- [ ] Implement safe stop, manual override behavior, and fault reporting.
- [ ] Test movement limits and stopping under representative failure conditions.

## Milestone 4 — Home Assistant

- [ ] Validate gateway/radio topology and MQTT discovery approach.
- [ ] Specify entities, commands, availability, state reporting, and authentication.
- [ ] Implement and document command validation and integration setup.

## Milestone 5 — Automation

- [ ] Add manual/automatic mode transitions and configurable operating parameters.
- [ ] Add time-based scheduling.
- [ ] Evaluate optional light and temperature sensors.
- [ ] Ensure automation cannot bypass movement limits or fault handling.
