#include "hardware/buttons.h"
#include "config.h"

Button btnGreet(    PIN_BTN_GREET);
Button btnApi(      PIN_BTN_API);
Button btnMap(      PIN_BTN_MAP);

void buttonsInit() {
  pinMode(          PIN_BTN_GREET,  INPUT_PULLUP);
  pinMode(          PIN_BTN_API,    INPUT_PULLUP);
  pinMode(          PIN_BTN_MAP,    INPUT_PULLUP);
}

bool buttonPressed(Button& b) {
  bool r = digitalRead(b.pin);
  uint32_t now = millis();
  
  if (r != b.raw) { b.raw = r; b.changed = now; }

  if (now - b.changed > DEBOUNCE_MS && r != b.stable) {
    b.stable = r;
    if (b.stable == LOW) return true;
  }

  return false;
}
