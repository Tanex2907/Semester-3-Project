#include "Wire.h"
#include <Arduino.h>
#include "SparkFun_BMI270_Arduino_Library.h"
#include "i2c/i2cManager.h"
#include "locomotion/locomotion.h"

extern TaskHandle_t taskReadGyroDataHandler;
extern BMI270 imu;

extern uint8_t i2cAddress; // 0x68

extern float angle;

void setupGyro();
void taskReadGyroData(void *params);

void calcAngle(float current,float prev, uint8_t time);

//We need to know the current angle
// we want to turn based on a random angle and turn as long as we havent hit that angle
