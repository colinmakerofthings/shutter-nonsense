# Home Assistant integration

## Recommendation: MQTT discovery, with an ESP-NOW gateway

The recommended initial Home Assistant path is MQTT discovery. An always-powered
controller/gateway can translate validated ESP-NOW messages to MQTT commands and
state, publishing Home Assistant discovery metadata. A dedicated gateway is preferable
to assuming that every actuator node can maintain Wi-Fi and ESP-NOW concurrently.
That coexistence depends on ESP32 variant, radio configuration, and network topology
and must be tested before implementation.

**Trade-offs:** MQTT is broadly supported, supports retained state and discovery, and
keeps HA integration loosely coupled to firmware. It requires a broker and Wi-Fi/IP
connectivity for the gateway. ESPHome provides convenient native entities and OTA
workflows, but custom ESP-NOW coordination and hardware-specific motor safety may
require substantial custom components and tighter coupling to ESPHome's runtime.
Therefore ESPHome is not the initial architecture recommendation.

## Planned entity and behavior

Expose a louvre-position entity only when position is measured or calibration makes
position estimates trustworthy. Report availability and faults separately, accept
bounded target commands, and publish state only after controller validation. The
exact MQTT topics, discovery schema, authentication, and gateway role remain to be
specified. Never place broker credentials in source control.

Neither MQTT nor ESPHome integration is implemented yet.
