#include "action_buttons_core.h"
#include <stdint.h>

typedef struct {
  uint8_t pin;
  btn_action_t state;
  uint32_t last_activated;
} btn_t;

static btn_t buttons[MAX_BUTTONS];
static uint8_t buttons_count;
static void (*buttons_activated)(uint8_t pin, btn_action_t action);

void buttons_init(uint8_t* pins, uint8_t count,
                  void (*activated_callback)(uint8_t pin, btn_action_t act)) {
  if (count > MAX_BUTTONS) {
    count = MAX_BUTTONS;
  }
  buttons_count = count;
  buttons_activated = activated_callback;

  for (uint8_t i = 0; i < buttons_count; i++) {
    buttons[i].pin = pins[i];
    buttons[i].state = BTN_RELEASED;
    buttons[i].last_activated = buttons_millis();
  }
}

void buttons_update() {
  for (uint8_t i = 0; i < buttons_count; i++) {
    btn_t* btn = &buttons[i];
    bool activated = buttons_read(btn->pin);
    btn_action_t state = btn->state;
    if (state == BTN_RELEASED && activated) {
      btn->state = BTN_PRESSED;
    } else if (state == BTN_PRESSED && activated) {
      if (buttons_millis() - btn->last_activated >= LONG_PRESS_MS) {
        btn->state = BTN_LONG_PRESS;
      }
    } else if (state != BTN_RELEASED && !activated) {
      btn->state = BTN_RELEASED;
    }
    if (state != btn->state && buttons_activated) {
      btn->last_activated = buttons_millis();
      buttons_activated(btn->pin, btn->state);
    }
  }
}
