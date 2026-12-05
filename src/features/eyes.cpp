#include "features/eyes.h"
#include "hardware/oled.h"
#include "config.h"
#include "features/text_overlay.h"

enum State { IDLE, BLINKING, WINKING };

static State    state = IDLE;
static uint32_t stateStart = 0;
static uint32_t blinkDur = BLINK_DURATION;
static uint32_t nextBlinkAt = 0;

static float    pupilX = 0;
static float    pupilTarget = 0;
static uint32_t nextLookAt = 0;

static uint32_t flashUntil = 0;
static uint32_t nextFlashAt = 0;

static bool alarmMode = false;

// ---------- розклад ----------
static void scheduleNextBlink() {
  if (alarmMode) nextBlinkAt = millis() + random(BLINK_MIN_PAUSE_ALARM, BLINK_MAX_PAUSE_ALARM);
  else           nextBlinkAt = millis() + random(BLINK_MIN_PAUSE, BLINK_MAX_PAUSE);
}

static void scheduleNextLook() {
  if (alarmMode) nextLookAt = millis() + random(LOOK_MIN_PAUSE_ALARM, LOOK_MAX_PAUSE_ALARM);
  else           nextLookAt = millis() + random(LOOK_MIN_PAUSE, LOOK_MAX_PAUSE);
}

// ---------- публічне керування ----------
void eyesInit() {
  scheduleNextBlink();
  scheduleNextLook();
}

void eyesSetAlarm(bool alarm, uint32_t now) {
  if (alarm == alarmMode) return;
  alarmMode = alarm;
  scheduleNextBlink();
  scheduleNextLook();
  nextFlashAt = now + 1500;
}

void eyesWink(uint32_t now) {
  state = WINKING;
  stateStart = now;
}

bool eyesIsWinking() { return state == WINKING; }

void eyesUpdate(uint32_t now) {
  if (state == IDLE && now >= nextBlinkAt) {
    state = BLINKING;
    stateStart = now;
    blinkDur = alarmMode ? BLINK_DURATION_ALARM : BLINK_DURATION;
  }
}

// ---------- малювання ----------
// angryDir: 0 = звичайне око, +1 = ліве зле (внутрішній край справа), -1 = праве зле
static void drawEye(int cx, float openness, int pupilOffset, int angryDir) {
  int h = (int)(EYE_H * openness);
  if (h < 3) h = 3;
  int r = min(12, h / 2);
  int x0 = cx - EYE_W / 2;
  int x1 = cx + EYE_W / 2;
  int top = EYE_CY - h / 2;

  display.fillRoundRect(x0, top, EYE_W, h, r, SSD1306_WHITE);
  if (h > 22) display.fillCircle(cx + pupilOffset, EYE_CY, PUPIL_R, SSD1306_BLACK);

  if (angryDir != 0 && h > 6) {
    int slant = (h * 45) / 100;
    if (angryDir > 0) {
      display.fillTriangle(x0 - 1, top - 1, x1 + 1, top - 1, x1 + 1, top + slant, SSD1306_BLACK);
    } else {
      display.fillTriangle(x0 - 1, top - 1, x1 + 1, top - 1, x0 - 1, top + slant, SSD1306_BLACK);
    }
  }
}

static void drawNose() {
  int prevX = 0, prevY = 0;
  for (int dx = -NOSE_HALF_W; dx <= NOSE_HALF_W; dx++) {
    int px = NOSE_CX + dx;
    int py = NOSE_APEX_Y + (dx * dx) / NOSE_HALF_W;
    if (dx > -NOSE_HALF_W) {
      display.drawLine(prevX, prevY, px, py, SSD1306_WHITE);
      display.drawLine(prevX, prevY + 1, px, py + 1, SSD1306_WHITE);
    }
    prevX = px;
    prevY = py;
  }
}

static float eyeOpenness(uint32_t t, uint32_t dur, float holdFrac) {
  float p = (float)t / dur;
  if (p >= 1.0f) return 1.0f;
  float closeEnd = (1.0f - holdFrac) / 2.0f;
  float openStart = closeEnd + holdFrac;
  float v;
  if (p < closeEnd)       v = 1.0f - p / closeEnd;
  else if (p < openStart) v = 0.0f;
  else                    v = (p - openStart) / (1.0f - openStart);
  return v * v * (3 - 2 * v);
}

static void updatePupils(uint32_t now) {
  if (now >= nextLookAt) {
    if (alarmMode) {
      int r = random(0, 5);                      // -8, -4, 0, 4, 8
      pupilTarget = (r - 2) * (PUPIL_MAX_OFFSET / 2);
    } else {
      int r = random(0, 4);                      // вліво, вправо, 2x центр
      if (r == 0)      pupilTarget = -PUPIL_MAX_OFFSET;
      else if (r == 1) pupilTarget = PUPIL_MAX_OFFSET;
      else             pupilTarget = 0;
    }
    scheduleNextLook();
  }
  float k = alarmMode ? 0.55f : 0.28f;
  pupilX += (pupilTarget - pupilX) * k;
}

void eyesRender(uint32_t now) {
  // тривога: короткий спалах усього екрана
  if (alarmMode) {
    if (now >= nextFlashAt) {
      flashUntil = now + FLASH_DURATION_MS;
      nextFlashAt = now + random(FLASH_MIN_PAUSE, FLASH_MAX_PAUSE);
    }
    if ((int32_t)(now - flashUntil) < 0) {
      display.fillScreen(SSD1306_WHITE);
      display.display();
      return;
    }
  }

  float left = 1.0f, right = 1.0f;

  if (state == BLINKING) {
    uint32_t t = now - stateStart;
    if (t >= blinkDur) { state = IDLE; scheduleNextBlink(); }
    else left = right = eyeOpenness(t, blinkDur, 0.1f);
  } else if (state == WINKING) {
    uint32_t t = now - stateStart;
    if (t >= WINK_DURATION) { state = IDLE; scheduleNextBlink(); }
    else right = eyeOpenness(t, WINK_DURATION, 0.35f);
  }

  updatePupils(now);
  int po = (int)(pupilX + (pupilX >= 0 ? 0.5f : -0.5f));

  display.clearDisplay();

  drawTopText(now);

  if (isMidText()) {
    drawMidText(now);
    display.display();

    return;
  }

  drawEye(EYE_L_X, left,  po, alarmMode ? +1 : 0);
  drawEye(EYE_R_X, right, po, alarmMode ? -1 : 0);
  drawNose();
  display.display();
}
