#include "features/screen.h"
#include "hardware/oled.h"
#include "config.h"
#include "network/wifi_manager.h"
#include "network/api_client.h"
#include "ukr_outline.h"
#include "audio_screen.h"
#include "hardware/buttons.h"

uint32_t lastDraw = 0;

uint32_t lastClickOld = 0;
u_int8_t countClickTimer = 0;

uint32_t lastActiveRandScreen = 0;
uint32_t lastActiveCheckerRandScreen = 0;
uint8_t  activeCheckerRand = 0;

uint8_t  displayMap[UKRAINE_BYTES];
uint8_t  displayPoints[UKRAINE_BYTES];

char     t3[32];
char     t2[32];
char     t2temp[64];

bool     rand_bool = false;
bool     isClick = false;

static const int MAP_STRIDE = (UKRAINE_W + 7) / 8;

static inline bool getPx(int x, int y) {
    return displayPoints[y * MAP_STRIDE + (x >> 3)] & (0x80 >> (x & 7));
}

static inline void setPx(int x, int y, bool on) {
    if (x < 0 || y < 0 || x >= UKRAINE_W || y >= UKRAINE_H) return;
    uint8_t mask = 0x80 >> (x & 7);
    uint8_t &b = displayPoints[y * MAP_STRIDE + (x >> 3)];
    if (on) b |= mask;
    else    b &= ~mask;
}

void drawMapOutlineScreen() {

    ukraine_renderMap_outline(displayMap);

    display.clearDisplay();
    display.drawBitmap(0, 0, displayMap, SCREEN_W, SCREEN_H, SSD1306_WHITE);
    display.display();
}

void drawNullScreen() {

    t3[0]='n'; t3[1]='u'; t3[2]='l'; t3[3]='l'; t3[4]='.'; t3[5]='.'; t3[6]=')'; t3[7]='\0';

    display.clearDisplay();
    display.setTextSize(3); display.setCursor(2, MID_TEXT_Y); display.setTextColor(SSD1306_WHITE);
    display.print(t3);
    display.display();
}

void drawTimerScreen(uint32_t now, uint32_t startTimer, uint32_t lastClick = 0) {

    uint32_t nowTimer = startTimer ? now - startTimer : now;

    snprintf(
        t3, sizeof(t3),
        "%02lu:%02lu.%01lu",
        (unsigned long)((nowTimer / 60000)),
        (unsigned long)((nowTimer % 60000) / 1000),
        (unsigned long)((nowTimer % 1000) / 100)
    );

    if (startTimer > lastClick && lastClick != 0 && countClickTimer != 0) {
        snprintf(t2temp, sizeof(t2temp), "%s", "");
        snprintf(t2, sizeof(t2), "%s", "");
        countClickTimer = 0;
        lastClickOld = lastClick;
    }

    if (lastClickOld < lastClick) {
        ++countClickTimer;
        if (countClickTimer < 3) {
            snprintf(
                t2temp, sizeof(t2temp),
                "%s %d)%02lu.%02lu",
                t2temp,
                (int) countClickTimer,
                (unsigned long)((lastClick - startTimer) / 1000),
                (unsigned long)(((lastClick - startTimer) % 1000) / 10)
            );
        } else if (countClickTimer > 2 && countClickTimer < 5) {
            snprintf(
                t2, sizeof(t2),
                "%s %d)%02lu.%02lu",
                t2,
                (int) countClickTimer,
                (unsigned long)((lastClick - startTimer) / 1000),
                (unsigned long)(((lastClick - startTimer) % 1000) / 10)
            );
        }


        lastClickOld = lastClick;
    }

    display.clearDisplay();

    display.setTextSize(3); display.setCursor(1, MID_TEXT_Y); display.setTextColor(SSD1306_WHITE);display.print(t3);
    display.setTextSize(1); display.setCursor(0, MID_TEXT_Y + 27); display.setTextColor(SSD1306_WHITE);display.print(t2temp);
    display.setTextSize(1); display.setCursor(0, MID_TEXT_Y + 38); display.setTextColor(SSD1306_WHITE);display.print(t2);

    display.display();
}

void drawNewTimerScreen(uint32_t now) {

    snprintf(
        t3, sizeof(t3), "%02lu:%02lu",
        (unsigned long)((now / 60000)),
        (unsigned long)((now % 60000) / 1000)
    );
    snprintf(t2, sizeof(t2), ".%02lu", (unsigned long)((now % 1000) / 10));

    display.clearDisplay();
    display.setTextSize(4); display.setCursor(4, MID_TEXT_Y - 4); display.setTextColor(SSD1306_WHITE); display.print(t3);
    display.setTextSize(2); display.setCursor(16, MID_TEXT_Y + 30); display.setTextColor(SSD1306_WHITE); display.print(t2);
    display.display();
}

void drawRandomPrintPointsScreen(uint32_t now) {
    if (now - lastDraw < DRAW_POINT_SHOW_MS) return;
    lastDraw = now;

    int rx = random(0, UKRAINE_W);
    int ry = random(0, UKRAINE_H);

    if (getPx(rx, ry)) {
        if (!random(0, 16)) {
            for (int dy = -16; dy <= 16; dy++) {
                for (int dx = -16; dx <= 16; dx++) {
                    if (dy*dy + dx*dx > 144) continue;
                    setPx(rx + dx, ry + dy, false);
                }
            }
        } else if (!random(0, 8)) {
            for (int dy = -2; dy <= 2; dy++) {
                for (int dx = -2; dx <= 2; dx++)
                    setPx(rx + dx, ry + dy, false);
            }
        } else if (!random(0, 4)) {
            for (int dy = -3; dy <= 3; dy++) {
                for (int dx = -3; dx <= 3; dx++) {
                    if (dy*dy + dx*dx > 9) continue;
                    setPx(rx + dx, ry + dy, false);
                }
            }
        }
    } else setPx(rx, ry, true);

    display.clearDisplay();
    display.drawBitmap(0, 0, displayPoints, UKRAINE_W, UKRAINE_H, SSD1306_WHITE);
    display.display();
}

void drawRandTrueOrFalseScreen(uint32_t now, uint32_t lastActive, uint32_t lastActiveChecker) {

    if (now - lastDraw < DRAW_POINT_SHOW_MS) return;
    lastDraw = now;
    display.clearDisplay();

    static long randByte, randPct, randMillion;

    if (lastActiveCheckerRandScreen < lastActiveChecker) {
        lastActiveCheckerRandScreen = lastActiveChecker;
        
        activeCheckerRand = activeCheckerRand + 1;
        if (activeCheckerRand == 4) activeCheckerRand = 0;

        Serial.println("btn 1, count: ");
        Serial.println(activeCheckerRand);
    }

    if (lastActiveRandScreen < lastActive) {
        lastActiveRandScreen = lastActive;
        rand_bool   = random(0, 2);
        randByte    = random(0, 8);
        randPct     = random(1, 100);
        randMillion = random(1, 1000000);
        isClick = !isClick;
    }


    if (activeCheckerRand == 0) {
        snprintf(t3, sizeof(t3), "bool: %s",
            rand_bool
                ? (isClick ? "true" : "TRUE")
                : (isClick ? "FALSE" : "false")
        );

        display.setTextSize(3);
        display.setCursor(10, 16);
    }
    if (activeCheckerRand == 1) {
        snprintf(t3, sizeof(t3), "byte:%ld", randByte);

        display.setTextSize(3);
        display.setCursor(2, 16);
    }
    if (activeCheckerRand == 2) {
        snprintf(t3, sizeof(t3), "%%: %ld", randPct);

        display.setTextSize(2);
        display.setCursor(10, 16);
    }
    if (activeCheckerRand == 3) {
        snprintf(t3, sizeof(t3), "^6:%ld", randMillion);

        display.setTextSize(2);
        display.setCursor(0, 26);
    }


    display.setTextColor(SSD1306_WHITE);
    display.print(t3);
    display.display();
}

void drawAudioScreen() {
  static uint16_t frameIdx = 0;
  static unsigned long lastMs = 0;
  const uint8_t* frames[] = {frame0, frame1, frame2, frame3, frame4, frame5, frame6, frame7, frame8, frame9, frame10, frame11, frame12, frame13, frame14, frame15, frame16, frame17, frame18, frame19, frame20, frame21, frame22, frame23, frame24, frame25, frame26, frame27};
  const uint16_t numFrames = 28;
  if (millis() - lastMs >= 100) {
    lastMs = millis();
    display.clearDisplay();
    display.drawBitmap(0, 0, frames[frameIdx], 128, 64, SSD1306_WHITE);
    display.display();
    frameIdx = (frameIdx + 1) % numFrames;
  }
}