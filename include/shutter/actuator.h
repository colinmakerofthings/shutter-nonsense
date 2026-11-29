#pragma once

#include <cstdint>

namespace shutter {

using PositionPermille = std::uint16_t;

constexpr PositionPermille kMinimumPosition = 0;
constexpr PositionPermille kMaximumPosition = 1000;

enum class ActuatorStatus : std::uint8_t {
  Unknown,
  Idle,
  Moving,
  Fault,
};

class Actuator {
 public:
  virtual ~Actuator() = default;

  virtual bool begin() = 0;
  virtual bool requestPosition(PositionPermille target) = 0;
  virtual void stop() = 0;
  virtual void update() = 0;
  virtual PositionPermille position() const = 0;
  virtual ActuatorStatus status() const = 0;
};

}  // namespace shutter
