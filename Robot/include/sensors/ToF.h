#pragma once

#include "Arduino.h"
#include "Wire.h"
#include "VL53L0X.h"
#include "i2c/i2cManager.h"
#include "locomotion/locomotion.h"

extern TaskHandle_t taskReadToFDataHandler;
extern VL53L0X sensor;

void setupToF();
void taskReadToFData(void *params);