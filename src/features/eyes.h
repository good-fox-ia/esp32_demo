#ifndef EYES_H
#define EYES_H

#include <Arduino.h>

void eyesInit();
void eyesSetAlarm(bool alarm, uint32_t now);   // викликати щокадру; реагує лише на зміну
void eyesWink(uint32_t now);
bool eyesIsWinking();
void eyesUpdate(uint32_t now);                 // запуск моргання за таймером
void eyesRender(uint32_t now);                 // повний кадр: текст + очі + ніс

#endif
