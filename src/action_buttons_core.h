#ifndef ACTION_BUTTONS_CORE_H
#define ACTION_BUTTONS_CORE_H

#include <stdint.h>
#include <stdbool.h>

#ifndef MAX_BUTTONS
#define MAX_BUTTONS 10
#endif

#ifndef LONG_PRESS_MS
#define LONG_PRESS_MS 1000
#endif

#ifdef __cplusplus
extern "C" {
#endif

  typedef enum {
    BTN_PRESSED,
    BTN_LONG_PRESS,
    BTN_RELEASED
  } btn_action_t;

  void buttons_init(uint8_t* pins, uint8_t count,
                    void (*activated_callback)(uint8_t pin, btn_action_t act));
  bool buttons_read(uint8_t pin);
  uint32_t buttons_millis();
  void buttons_update();

#ifdef __cplusplus
}
#endif

#endif
