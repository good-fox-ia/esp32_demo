#ifndef OLED_H
#define OLED_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

extern Adafruit_SSD1306 display;

bool oledInit();   // Wire + display.begin(); false, якщо дисплей не знайдено

#endif