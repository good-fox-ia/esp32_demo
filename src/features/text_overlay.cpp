#include "features/text_overlay.h"
#include "hardware/oled.h"
#include "config.h"

static char     topText[32] = "";
static int      topX = 0;
static uint32_t topUntil = 0;

static char     midText[256] = "";
static int      midX = 0;
static uint32_t midUntil = 0;

void setTopText(const char* s, uint32_t durationMs, int x) {
  strncpy(topText, s, sizeof(topText) - 1);
  topText[sizeof(topText) - 1] = '\0';
  topX = x;
  topUntil = millis() + durationMs;
}

void setMidText(const char* s, uint32_t durationMs, int x) {
  strncpy(midText, s, sizeof(midText) - 1);
  midText[sizeof(midText) - 1] = '\0';
  midX = x;
  midUntil = millis() + durationMs;
}

void drawTopText(uint32_t now) {
  if (topText[0] == '\0') return;
  if ((int32_t)(now - topUntil) < 0) {
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(topX, TOP_TEXT_Y);
    display.print(topText);
  } else {
    topText[0] = '\0';
  }
}

bool isMidText() {return (midText[0] != '\0');}

void drawMidText(uint32_t now) {
  if (midText[0] == '\0') return;
  if ((int32_t)(now - midUntil) < 0) {
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(midX, MID_TEXT_Y);
    display.print(midText);
  } else {
    midText[0] = '\0';
  }
}
