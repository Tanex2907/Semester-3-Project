#include "Wire.h"
#include "Arduino.h"
#include "SparkFun_BMI270_Arduino_Library.h"
#include "i2c_mutex.h"

extern TaskHandle_t taskReadGyroDataHandler;
extern BMI270 imu;

extern uint8_t i2cAddress; // 0x68


void taskReadGyroData(void *params);