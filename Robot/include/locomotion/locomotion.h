#pragma once
#include <Arduino.h>

#define BITSTART            BIT0
#define BITHIT              BIT1

#define DIR1                26
#define DIR2                27
#define PWM1                25
#define PWM2                32

#define SPEED               69
extern EventGroupHandle_t eventGroupLocomotionEvent;

extern TaskHandle_t taskForwardHandler;
extern TaskHandle_t taskBackwardHandler;
extern TaskHandle_t taskRotateHandler;

void setupLocomotion();
void taskForward(void *params);
void taskBackward(void *params);
void taskRotate(void *params);