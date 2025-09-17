#pragma once

#include "action_buttons_core.h"
#include <Arduino.h>

class ActionButtons {
public:
    ActionButtons(uint8_t* pins, uint8_t count,
                  void (*activated_callback)(uint8_t pin, btn_action_t act));
    void update();
};
