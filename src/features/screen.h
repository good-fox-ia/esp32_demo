#pragma once
#include <stdint.h>

struct Button;

void drawMapOutlineScreen();                                                                        // повноекранна карта
void drawNullScreen();                                                                              // null
void drawTimerScreen(uint32_t now, uint32_t startTimer, uint32_t lastClick);                        // timer
void drawNewTimerScreen(uint32_t now);                                                              // timer new
void drawRandomPrintPointsScreen(uint32_t now);                                                     // random print points
void drawRandTrueOrFalseScreen(uint32_t now, uint32_t lastActive, uint32_t lastActiveChecker);      // print true or false
void drawAudioScreen();                                                                             // draw audio print