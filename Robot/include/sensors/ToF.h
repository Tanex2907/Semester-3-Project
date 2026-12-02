#include "Arduino.h"
#include "Wire.h"
#include "VL53L0X.h"
#include "i2c_mutex.h"

extern TaskHandle_t taskReadGyroDataHandler;
extern VL53L0X sensor;

void setupi2c();
void taskReadToFData(void *params);