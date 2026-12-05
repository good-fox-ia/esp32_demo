#ifndef ALERTS_H
#define ALERTS_H

#include <Arduino.h>
#include <ArduinoJson.h>

bool alertsAlarmActive();                    // тривога у м. Київ
void alertsApply(JsonObjectConst states);    // розібрати "states" з API (викликається з API-задачі)
void alertsTick(uint32_t now);               // планувальник опитування API
void alertsDrawMapScreen(uint32_t now);      // повноекранна карта

#endif
