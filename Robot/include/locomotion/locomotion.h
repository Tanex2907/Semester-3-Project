#pragma once
#include <Arduino.h>
#include "sensors/gyro.h"
#include "notification/notification.h"

#define FORWARDS            BIT0
#define BACKWARDS           BIT1
#define TURNING             BIT2
#define FULLSTOP            BIT3

#define DIR1                26
#define DIR2                27
#define PWM1                25
#define PWM2                32

#define SPEED               150
extern int randomAngle;
extern EventGroupHandle_t eventGroupLocomotionEvent;

extern TaskHandle_t taskForwardHandler;
extern TaskHandle_t taskBackwardHandler;
extern TaskHandle_t taskRotateHandler;
extern TaskHandle_t taskFullstopHandler;

void setupLocomotion();

//Run when forwards
void taskForward(void *params);

//Run when backwards
void taskBackward(void *params);

//Run when turning
void taskRotate(void *params);

//run when fullstop
void taskFullstop(void *params);