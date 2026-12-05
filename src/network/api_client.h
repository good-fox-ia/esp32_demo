#ifndef API_CLIENT_H
#define API_CLIENT_H

#include <Arduino.h>

enum class ApiKind : uint8_t { Time, CatFact, Alerts };

// Запускає запит у фоновій задачі. false, якщо попередній ще виконується.
bool apiStart(ApiKind kind, bool beep);

// Викликати в loop(): виводить результат (текст + звук) у головному потоці
void apiHandleResult();

#endif
