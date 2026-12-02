#include "sensors/gyro.h"
#include "sensors/ToF.h"
SemaphoreHandle_t i2cMutex = NULL;

void setupi2c()
{
    Wire.begin(); 

    //Setting up Mutexes? mutexi? mutexs? a flock of mutexi

    i2cMutex = xSemaphoreCreateMutex();
    //setting up ToF
    sensor.setTimeout(500);
    if (!sensor.init()) {
        Serial.println("Can't find VL53L0X");
    }
    sensor.startContinuous();

    //Setting up Gyro

    while(imu.beginI2C(i2cAddress) != BMI2_OK)
    {
        delay(1000);
    }
}