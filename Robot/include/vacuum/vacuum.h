#pragma once
#include <Arduino.h>

#define DIRVAC          11 //temporary value
#define PWMVAC          12 //temporary value

#define VACSPEED        67 //temporary value

extern TaskHandle_t taskVacuumStartHandler;
extern TaskHandle_t taskVacuumStopHandler;

void setupVacuum();
void taskVacuumStart(void *params);
void taskVacuumStop(void *params);