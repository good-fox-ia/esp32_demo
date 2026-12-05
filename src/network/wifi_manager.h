#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

void wifiInit();            // WiFi.mode(STA), вимкнути autoReconnect
void wifiTick();            // викликати в loop(), неблокуюче
bool wifiIsConnected();

#endif
