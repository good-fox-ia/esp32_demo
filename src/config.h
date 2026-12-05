#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ---------- API ----------
static const char* const API_URL_TIME   = "https://timeapi.io/api/Time/current/zone?timeZone=Europe/Kyiv";
static const char* const API_URL_CATS   = "https://catfact.ninja/fact";
static const char* const API_URL_ALERTS = "https://ubilling.net.ua/aerialalerts/";

// ---------- Піни ----------
#define PIN_SDA         21
#define PIN_SCL         22
#define PIN_BTN_GREET   27
#define PIN_BTN_API     14
#define PIN_BTN_MAP     33
#define PIN_ACTIVE      26
#define PIN_PASSIVE     32

// ---------- Дисплей ----------
#define SCREEN_W  128
#define SCREEN_H  64
#define OLED_ADDR 0x3C

// ---------- Геометрія очей (нижня секція: y = 16..63) ----------
const int EYE_W   = 36;
const int EYE_H   = 40;
const int EYE_CY  = 40;
const int EYE_L_X = 32;
const int EYE_R_X = 96;
const int PUPIL_R = 7;
const int PUPIL_MAX_OFFSET = 8;

// ---------- Ніс ----------
const int NOSE_CX     = 64;
const int NOSE_APEX_Y = 45;
const int NOSE_HALF_W = 3;

// ---------- Текстові секції ----------
const int TOP_TEXT_Y = 0;    // y = 0..15
const int MID_TEXT_Y = 16;   // y = 16..63

// ---------- Таймінги (мс) ----------
const uint32_t BLINK_DURATION        = 900;
const uint32_t BLINK_MIN_PAUSE       = 2500;
const uint32_t BLINK_MAX_PAUSE       = 5000;
const uint32_t BLINK_DURATION_ALARM  = 450;
const uint32_t BLINK_MIN_PAUSE_ALARM = 600;
const uint32_t BLINK_MAX_PAUSE_ALARM = 1600;

const uint32_t LOOK_MIN_PAUSE        = 1500;
const uint32_t LOOK_MAX_PAUSE        = 4000;
const uint32_t LOOK_MIN_PAUSE_ALARM  = 350;
const uint32_t LOOK_MAX_PAUSE_ALARM  = 1000;

const uint32_t FLASH_DURATION_MS     = 120;
const uint32_t FLASH_MIN_PAUSE       = 4000;
const uint32_t FLASH_MAX_PAUSE       = 8000;

const uint32_t WINK_DURATION   = 1500;
const uint32_t FRAME_INTERVAL  = 25;
const uint32_t DEBOUNCE_MS     = 30;
const uint32_t RESULT_SHOW_MS  = 5000;

const uint32_t DRAW_POINT_SHOW_MS  = 5;

const uint32_t ALERT_POLL_MS   = 60000;   // перевірка тривоги раз на хвилину

#endif
