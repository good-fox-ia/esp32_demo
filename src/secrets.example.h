// Скопіюй цей файл у secrets.h і впиши свої мережі.
// secrets.h має бути в .gitignore. Підключати його тільки з wifi_manager.cpp.
#ifndef SECRETS_H
#define SECRETS_H

// { SSID, пароль }. Пріоритет від 0-го елемента. Тільки 2.4 ГГц.
static const char* const WIFI_NETWORKS[][2] = {
  { "your-ssid-1", "your-password-1" },
  { "your-ssid-2", "your-password-2" },
};

#endif
