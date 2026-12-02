#include "i2c/i2cManager.h"
SemaphoreHandle_t i2cMutex = NULL;

void setup_i2c()
{
    Wire.begin(); 

    i2cMutex = xSemaphoreCreateMutex();
}