#include "network/api_client.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"
#include "hardware/sound.h"
#include "features/text_overlay.h"
#include "features/alerts.h"
#include "network/wifi_manager.h"

struct ApiResult {
  volatile bool busy;
  volatile bool done;
  ApiKind kind;
  bool    ok;
  char    text[256];
};
static ApiResult api = { false, false, ApiKind::Time, false, "" };

static const char* urlFor(ApiKind k) {
  switch (k) {
    case ApiKind::Time:    return API_URL_TIME;
    case ApiKind::CatFact: return API_URL_CATS;
    case ApiKind::Alerts:  return API_URL_ALERTS;
  }
  return API_URL_TIME;
}

static void apiFail(const char* msg) {
  api.ok = false;
  strncpy(api.text, msg, sizeof(api.text) - 1);
  api.text[sizeof(api.text) - 1] = '\0';
}

// ---------- парсери ----------
static void parseTime(JsonDocument& doc, const DeserializationError& err) {
  if (err || !doc["hour"].is<int>()) { apiFail("ERR: bad JSON"); return; }
  api.ok = true;
  snprintf(api.text, sizeof(api.text), "your time %02d:%02d:%02d",
           (int)doc["hour"], (int)doc["minute"], (int)doc["seconds"]);
}

static void parseCatFact(JsonDocument& doc, const DeserializationError& err) {
  if (err || !doc["fact"].is<const char*>()) { apiFail("ERR: bad JSON"); return; }
  api.ok = true;
  snprintf(api.text, sizeof(api.text), "%s", doc["fact"].as<const char*>());
}

static void parseAlerts(JsonDocument& doc, const DeserializationError& err) {
  if (err || !doc["states"].is<JsonObject>()) { apiFail("ERR API"); return; }
  api.ok = true;
  alertsApply(doc["states"].as<JsonObject>());
}

// ---------- задача ----------
static void apiTask(void*) {
  const ApiKind kind = api.kind;

  if (!wifiIsConnected()) {
    apiFail("ERR: no WiFi");
  } else {
    WiFiClientSecure client;
    client.setInsecure();   // без перевірки сертифіката (для тесту)
    HTTPClient http;
    http.setTimeout(8000);

    const char* url = urlFor(kind);
    Serial.println(url);

    if (!http.begin(client, url)) {
      apiFail("ERR: begin");
    } else {
      int code = http.GET();
      if (code == 200) {
        String body = http.getString();
        JsonDocument doc;
        DeserializationError err = deserializeJson(doc, body);

        switch (kind) {
          case ApiKind::Time:    parseTime(doc, err);    break;
          case ApiKind::CatFact: parseCatFact(doc, err); break;
          case ApiKind::Alerts:  parseAlerts(doc, err);  break;
        }
      } else if (code < 0) {
        char buf[32];
        snprintf(buf, sizeof(buf), "ERR: conn %d", code);
        apiFail(buf);
      } else {
        char buf[32];
        snprintf(buf, sizeof(buf), "ERR: HTTP %d", code);
        apiFail(buf);
      }
      http.end();
    }
  }

  api.done = true;
  api.busy = false;
  vTaskDelete(NULL);
}

// ---------- публічне API ----------
bool apiStart(ApiKind kind, bool beep) {
  if (api.busy) return false;

  api.busy = true;
  api.done = false;
  api.ok   = false;
  api.kind = kind;
  api.text[0] = '\0';

  if (beep) soundBeepOne();
  if (kind == ApiKind::CatFact) setTopText("Request...", 20000, 4);

  if (xTaskCreate(apiTask, "api", 10240, nullptr, 1, nullptr) != pdPASS) {
    api.busy = false;   // інакше busy залишився б true назавжди
    return false;
  }
  return true;
}

void apiHandleResult() {
  if (!api.done) return;
  api.done = false;

  if (api.kind == ApiKind::Alerts) return;   // тихий запит: без тексту й звуку

  if (!api.ok) {
    setTopText(api.text, RESULT_SHOW_MS, 4);
    soundBeepLong();
    return;
  }

  setTopText("", 0, 4); // прибрати "Request..."
  if (api.kind == ApiKind::CatFact)     setMidText(api.text, RESULT_SHOW_MS, 4);
  else if (api.kind == ApiKind::Time)   setTopText(api.text, RESULT_SHOW_MS, 4);
  else                                  setTopText(".. .", 0, 4);

  soundBeepTwo();
}
