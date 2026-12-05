#ifndef SOUND_H
#define SOUND_H

void soundInit();
void updateSound();        // викликати в loop()

void soundGreeting();      // мелодія + активний бузер
void soundBeepOne();       // 1 короткий
void soundBeepTwo();       // 2 короткі (успіх)
void soundBeepLong();      // 1 довгий (помилка)

#endif
