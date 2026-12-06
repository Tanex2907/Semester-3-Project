#pragma once
#include <Arduino.h>

#define ENVAC           12
#define INVAC1          13 
#define INVAC2          14

#define VACSPEED        67

extern TaskHandle_t taskVacuumStartHandler;
extern TaskHandle_t taskVacuumStopHandler;

void setupVacuum();
void taskVacuumStart(void *params);
void taskVacuumStop(void *params);