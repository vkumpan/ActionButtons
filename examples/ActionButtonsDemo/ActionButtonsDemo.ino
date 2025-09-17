#include <ActionButtons.h>

void buttons_activated_callback(uint8_t pin, btn_action_t action) {
  if (pin == 2 && action == BTN_PRESSED) {
    Serial.println("Button 2 PRESSED");
  }
  if (action == BTN_LONG_PRESS) {
    Serial.println("LONG PRESS");
  }
  if (pin == 2 && action == BTN_RELEASED) {
    Serial.println("Button 2 RELEASED");
  }
  if (pin == 3 && action == BTN_RELEASED) {
    Serial.println("Button 3 RELEASED");
  }
  if (pin == 4) {
    Serial.println("Button 4 activated");
  }
}
uint8_t buttons[] = { 2, 3, 4 };
ActionButtons btns(buttons, 3, &buttons_activated_callback);

void setup() {
  Serial.begin(9600);
}

void loop() {
  btns.update();
  delay(100);
}
