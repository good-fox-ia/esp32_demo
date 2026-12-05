#include "hardware/oled.h"
#include <Wire.h>
#include "config.h"

Adafruit_SSD1306 display(SCREEN_W, SCREEN_H, &Wire, -1);

bool oledInit() {
  Wire.begin(PIN_SDA, PIN_SCL);

  return display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
}