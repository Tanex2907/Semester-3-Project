#include "sensors/gyro.h"

TaskHandle_t taskReadGyroDataHandler = NULL;
BMI270 imu;

float currentSpeed, prevSpeed;
float angle = 0;
int iterTime = 10;
float offset = 0.061;

#define ERROR           1.28

uint8_t i2cAddress = BMI2_I2C_PRIM_ADDR;
int gyroAccelStuckCounter;

void setupGyro()
{
    while(imu.beginI2C(i2cAddress) != BMI2_OK)
    {
        delay(1000);
    }
    
    while (imu.performGyroOffsetCalibration() != BMI2_OK)
    {
        delay(10);
    } 
}

void taskReadGyroData(void *params)
{
    while (true){
        xEventGroupWaitBits(eventGroupLocomotionEvent, TURNING, pdFALSE, pdFALSE, portMAX_DELAY);
        if (xSemaphoreTake(i2cMutex,portMAX_DELAY) == pdTRUE) {
            prevSpeed = currentSpeed;
            imu.getSensorData();
            currentSpeed = imu.data.gyroZ + offset;
            xSemaphoreGive(i2cMutex);

            currentSpeed = (fabsf(currentSpeed) > 0.100) ? currentSpeed : 0.0;
            calcAngle(currentSpeed, prevSpeed, iterTime);
        } 
        if(imu.data.gyroZ == 0) {
            gyroAccelStuckCounter++;
        } else
        {
            gyroAccelStuckCounter = 0;
        }

        if(gyroAccelStuckCounter >= 1000)
        {
            gyroAccelStuckCounter = 0;
            notifyStuck();
            xEventGroupClearBits(eventGroupLocomotionEvent, TURNING);
            xEventGroupSetBits(eventGroupLocomotionEvent, FULLSTOP);
        }
        
    vTaskDelay(pdMS_TO_TICKS(iterTime));
    }   
}

void calcAngle(float current,float prev, uint8_t time)
{
    //If we ever turn another direction then remove abs
    angle += abs(ERROR * 0.5 * (current + prev) * time / 1000);
}