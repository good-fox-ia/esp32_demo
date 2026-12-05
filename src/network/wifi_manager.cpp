#include "network/wifi_manager.h"
#include <Arduino.h>
#include <WiFi.h>
#include "secrets.h"

static const int      WIFI_NETWORK_COUNT = sizeof(WIFI_NETWORKS) / sizeof(WIFI_NETWORKS[0]);
static const uint32_t WIFI_ATTEMPT_MS    = 10000;

static int        wifiIdx = 0;
static bool       wifiTrying = false;
static bool       wifiWasConnected = false;
static uint32_t   wifiAttemptStart = 0;

bool wifiIsConnected() { return WiFi.status() == WL_CONNECTED; }

void wifiInit() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(false);
}

static void wifiStartAttempt() {
  WiFi.disconnect();
  WiFi.begin(WIFI_NETWORKS[wifiIdx][0], WIFI_NETWORKS[wifiIdx][1]);
  wifiAttemptStart = millis();
  wifiTrying = true;
}

void consoleLog() {
  Serial.print("WiFi OK: ");
  Serial.print(WiFi.SSID());
  Serial.print("  IP: ");
  Serial.println(WiFi.localIP());
}

void wifiTick() {
  uint32_t now = millis();

  if (WiFi.status() == WL_CONNECTED) {
    if (!wifiWasConnected) {
      wifiWasConnected = true;
      wifiTrying = false;
      consoleLog();
    }
    return;
  }

  if (wifiWasConnected) {          // зв'язок втрачено: знову з найвищого пріоритету
    wifiWasConnected = false;
    wifiIdx = 0;
    wifiStartAttempt();
    return;
  }

  if (!wifiTrying) {
    wifiStartAttempt();
    return;
  }

  if (now - wifiAttemptStart >= WIFI_ATTEMPT_MS) {   // не вийшло: наступна мережа
    wifiIdx = (wifiIdx + 1) % WIFI_NETWORK_COUNT;
    wifiStartAttempt();
  }
}