#include "hardware/sound.h"
#include <Arduino.h>
#include "config.h"

struct Note { uint16_t freq; uint16_t dur; };

static const Note GREETING[] = {
  {523, 120}, {659, 120}, {784, 120}, {1047, 300},
  {0, 60}, {784, 100}, {1047, 350}
};
static const Note BEEP_ONE[]  = { {880, 120} };
static const Note BEEP_TWO[]  = { {880, 90}, {0, 90}, {880, 90} };
static const Note BEEP_LONG[] = { {330, 800} };

#define LEN(a) ((int)(sizeof(a) / sizeof((a)[0])))

static const Note* seq = nullptr;
static int      seqLen = 0;
static int      seqIdx = 0;
static bool     seqPlaying = false;
static bool     seqUseActive = false;
static uint32_t seqStart = 0;
static uint32_t seqNoteStart = 0;

static void passiveTone(uint16_t freq) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWriteTone(PIN_PASSIVE, freq);
#else
  ledcWriteTone(0, freq);
#endif
}

void soundInit() {
  pinMode(PIN_ACTIVE, OUTPUT);
  digitalWrite(PIN_ACTIVE, LOW);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_PASSIVE, 2000, 8);
#else
  ledcSetup(0, 2000, 8);
  ledcAttachPin(PIN_PASSIVE, 0);
#endif
  passiveTone(0);
}

static void startSequence(const Note* s, int n, bool withActive) {
  seq = s;
  seqLen = n;
  seqIdx = 0;
  seqUseActive = withActive;
  seqPlaying = true;
  seqStart = seqNoteStart = millis();
  passiveTone(seq[0].freq);
}

void soundGreeting() { startSequence(GREETING, LEN(GREETING), true); }
void soundBeepOne()  { startSequence(BEEP_ONE,  LEN(BEEP_ONE),  false); }
void soundBeepTwo()  { startSequence(BEEP_TWO,  LEN(BEEP_TWO),  false); }
void soundBeepLong() { startSequence(BEEP_LONG, LEN(BEEP_LONG), false); }

void updateSound() {
  if (!seqPlaying) return;
  uint32_t now = millis();

  if (seqUseActive) {
    uint32_t t = now - seqStart;
    bool on = (t < 80) || (t >= 140 && t < 220);
    digitalWrite(PIN_ACTIVE, on ? HIGH : LOW);
  }

  if (now - seqNoteStart >= seq[seqIdx].dur) {
    seqIdx++;
    if (seqIdx >= seqLen) {
      seqPlaying = false;
      passiveTone(0);
      digitalWrite(PIN_ACTIVE, LOW);
      return;
    }
    seqNoteStart = now;
    passiveTone(seq[seqIdx].freq);
  }
}
