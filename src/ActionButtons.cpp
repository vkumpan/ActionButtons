#include <stdint.h>
#include "Arduino.h"
#include "ActionButtons.h"

bool buttons_read(uint8_t pin) {
  return digitalRead(pin) == HIGH;
}

uint32_t buttons_millis() {
  return millis();
}

ActionButtons::ActionButtons(uint8_t* pins, uint8_t count,
                  void (*activated_callback)(uint8_t pin, btn_action_t act)) {
  for (uint8_t i = 0; i < count; i++) {
    pinMode(pins[i], INPUT);
  }
  buttons_init(pins, count, activated_callback);
}

void ActionButtons::update() {
  buttons_update();
}
