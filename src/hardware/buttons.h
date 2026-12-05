#ifndef BUTTONS_H
#define BUTTONS_H

#include <Arduino.h>

struct Button {
  uint8_t  pin;
  bool     raw;
  bool     stable;
  uint32_t changed;
  explicit Button(uint8_t p) : pin(p), raw(HIGH), stable(HIGH), changed(0) {}
};

extern Button btnGreet;
extern Button btnApi;
extern Button btnMap;

void buttonsInit();

// true — рівно в момент натискання
bool buttonPressed(Button& b);

// true, поки кнопка утримується
inline bool buttonHeld(const Button& b) { return b.stable == LOW; }

#endif