#include "features/alerts.h"
#include "hardware/oled.h"
#include "config.h"
#include "network/wifi_manager.h"
#include "network/api_client.h"
#include "ukr_outline.h"

#define MAX_UKRAINE_REGIONS 30

static uint8_t        mapBuf[UKRAINE_BYTES];
static volatile bool  alarmKyiv = false;

static uint32_t       lastPoll = 0;
static bool           firstPollDone = false;

bool alertsAlarmActive() { return alarmKyiv; }

void alertsApply(JsonObjectConst states) {
  const char* alerts[MAX_UKRAINE_REGIONS];   // вказівники на ключі doc, живуть лише під час виклику
  uint8_t count = 0;

  for (JsonPairConst kv : states) {
    if (!kv.value()["alertnow"].is<bool>()) continue;

    const char* name = kv.key().c_str();
    bool on = kv.value()["alertnow"].as<bool>();

    if (strcmp(name, "м. Київ") == 0) alarmKyiv = on;
    if (on && count < MAX_UKRAINE_REGIONS) alerts[count++] = name;
  }

  ukraine_setAlerts(alerts, count);   // копіює у власний стан, тож вказівники далі не потрібні
}

// Одразу після підключення до Wi-Fi, далі раз на ALERT_POLL_MS
void alertsTick(uint32_t now) {
  if (!wifiIsConnected()) return;
  if (firstPollDone && (uint32_t)(now - lastPoll) < ALERT_POLL_MS) return;

  if (apiStart(ApiKind::Alerts, false)) {
    firstPollDone = true;
    lastPoll = now;
  }
}

void drawMapScreen() {
  display.clearDisplay();
  display.drawBitmap(0, 0, mapBuf, SCREEN_W, SCREEN_H, SSD1306_WHITE);
  display.display();
}

void alertsDrawMapScreen(uint32_t now) {
  ukraine_tick(now, mapBuf);
  drawMapScreen();
}
