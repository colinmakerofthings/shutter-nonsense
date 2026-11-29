#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("Shutter Nonsense booting");
  Serial.println("Firmware foundation only; actuator and radio are not configured.");
}

void loop() {
  // Keep the foundation non-blocking as controller services are added.
  delay(10);
}
