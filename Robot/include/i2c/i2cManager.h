#pragma once
#include <Arduino.h>
#include <Wire.h>

extern SemaphoreHandle_t i2cMutex;

void setup_i2c();