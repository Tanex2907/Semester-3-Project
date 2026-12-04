#pragma once

#include "Arduino.h"
#include "Wire.h"
#include "VL53L0X.h"
#include "i2c/i2cManager.h"
#include "locomotion/locomotion.h"
#include "sensors/gyro.h"

extern TaskHandle_t taskReadToFDataHandler;
extern VL53L0X sensor;
extern float speed;

void setupToF();
void calculateSpeed(uint16_t current, uint16_t past, uint16_t time);

void taskReadToFData(void *params);
