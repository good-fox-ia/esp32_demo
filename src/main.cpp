/*
  ESP32-WROOM-32 + OLED SSD1306 128x64 (I2C) + 3 кнопки + 2 бузери + Wi-Fi

  Підключення:
    OLED:               SDA -> GPIO21, SCL -> GPIO22, VCC -> 3V3, GND -> GND
    Кнопка 1 (привіт):  GPIO27 <-> GND
    Кнопка 2 (кіт-факт):GPIO14 <-> GND
    Кнопка 3 (карта):   GPIO33 <-> GND (поки утримується)
    Активний бузер:     (+) -> GPIO26, (-) -> GND
    Пасивний бузер:     (+) -> GPIO32, (-) -> GND

  Бібліотеки: Adafruit SSD1306, Adafruit GFX Library, ArduinoJson 7.x

  Модулі: config, secrets, oled, wifi_manager, sound, buttons,
          text_overlay, eyes, alerts, ukr_outline.h, api_client
*/

#include <Arduino.h>
#include "config.h"
#include "hardware/oled.h"
#include "network/wifi_manager.h"
#include "hardware/sound.h"
#include "hardware/buttons.h"
#include "features/text_overlay.h"
#include "features/eyes.h"
#include "features/alerts.h"
#include "features/screen.h"
#include "network/api_client.h"

static uint32_t lastFrame                       =   0;

static uint32_t lastClickTimer                  =   0;
static uint32_t startTimer                      =   0;

static uint32_t lastActiveRandScreen            =   0;
static uint32_t lastActiveCheckerRandScreen     =   0;

static bool     isGetNewRandomByScreen          =   false;


typedef void (*ScreenFn)(uint32_t now);

enum ScreenId : uint8_t {
  SCREEN_EYES,
  SCREEN_MAP,
  SCREEN_OUTLINE_MAP,
  SCREEN_NULL,
  SCREEN_TIMER,
  SCREEN_NEXT_TIMER,
  SCREEN_RANDOM_POINTS,
  SCREEN_RAND_TRUE_FALSE,
  SCREEN_AUDIO,
  SCREEN_COUNT
};

static uint8_t currentScreen = SCREEN_EYES;

static const ScreenFn screens[SCREEN_COUNT] = {
  /* SCREEN_EYES            */ eyesRender,
  /* SCREEN_MAP             */ alertsDrawMapScreen,
  /* SCREEN_OUTLINE_MAP     */ [](uint32_t)         { drawMapOutlineScreen(); },
  /* SCREEN_NULL            */ [](uint32_t)         { drawNullScreen(); },
  /* SCREEN_TIMER           */ [](uint32_t now)     { drawTimerScreen(now, startTimer, lastClickTimer); },
  /* SCREEN_NEXT_TIMER      */ drawNewTimerScreen,
  /* SCREEN_RANDOM_POINTS   */ drawRandomPrintPointsScreen,
  /* SCREEN_RAND_TRUE_FALSE */ [](uint32_t now)     { drawRandTrueOrFalseScreen(now, lastActiveRandScreen, lastActiveCheckerRandScreen); },
                               [](uint32_t)         { drawAudioScreen(); },
};

static void setScreen(uint8_t index) {
  if (index >= SCREEN_COUNT) return;

  currentScreen = index;
}

static void render(uint32_t now) {
  if (now - lastFrame < FRAME_INTERVAL) return;
  lastFrame = now;

  screens[currentScreen](now);
}


void setup() {
  Serial.begin(115200);
  if (!oledInit()) { Serial.println("SSD1306 ERROR"); while (true) delay(1000); }

  buttonsInit();
  soundInit();


  wifiInit();

  randomSeed(esp_random());
  eyesInit();

  Serial.println("Start");
  render(millis());
}

void loop() {
  uint32_t now = millis();
  // Serial.println("Pressed");

  wifiTick();
  eyesSetAlarm(alertsAlarmActive(), now);

  // Кнопка 1: привітання + підморгування + запит часу
  if (buttonPressed(btnGreet)) {

    Serial.println("buttonPressed 1");

    if (currentScreen == SCREEN_RAND_TRUE_FALSE) {
      lastActiveCheckerRandScreen = now;
      return;
    }

    if (currentScreen == SCREEN_TIMER) {
      startTimer = now;
      return;
    }

    eyesWink(now);
    soundGreeting();
    setTopText("hi user ..)", WINK_DURATION, 24);
    apiStart(ApiKind::Time, false);   // без beep, щоб не перебити мелодію привітання
  }

  // Кнопка 2
  if (buttonPressed(btnApi)) {

    Serial.println("buttonPressed 2");

    if      (currentScreen == SCREEN_RAND_TRUE_FALSE)   lastActiveRandScreen  = now;
    else if (currentScreen == SCREEN_TIMER)             lastClickTimer        = now;
    else
      apiStart(ApiKind::CatFact, true);
  }

  // Кнопка 3
  if (buttonPressed(btnMap)) setScreen((currentScreen + 1) % SCREEN_COUNT);

  alertsTick(now);
  eyesUpdate(now);
  apiHandleResult();
  updateSound();

  render(now);
}
