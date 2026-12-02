#include "Wire.h"
#include <Arduino.h>
#include "SparkFun_BMI270_Arduino_Library.h"
#include "i2c/i2cManager.h"

extern TaskHandle_t taskReadGyroDataHandler;
extern BMI270 imu;

extern uint8_t i2cAddress; // 0x68

void setupGyro();
void taskReadGyroData(void *params);