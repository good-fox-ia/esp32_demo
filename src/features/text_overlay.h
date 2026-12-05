#ifndef TEXT_OVERLAY_H
#define TEXT_OVERLAY_H

#include <Arduino.h>

// Верхня смуга (y = 0..15, розмір 1) і середня секція (y = 16..63, розмір 2)
void setTopText(const char* s, uint32_t durationMs, int x);
void setMidText(const char* s, uint32_t durationMs, int x);

void drawTopText(uint32_t now);

bool isMidText();
void drawMidText(uint32_t now);

#endif
