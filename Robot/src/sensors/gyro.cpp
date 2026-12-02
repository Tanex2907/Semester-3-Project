#include "sensors/gyro.h"

TaskHandle_t taskReadGyroDataHandler = NULL;
BMI270 imu;

uint8_t i2cAddress = BMI2_I2C_PRIM_ADDR;

void taskReadGyroData(void *params)
{
    while (true){
        if (xSemaphoreTake(i2cMutex,portMAX_DELAY) == pdTRUE) {
            imu.getSensorData();
            xSemaphoreGive(i2cMutex);
            Serial.print(imu.data.accelX, 3);
            Serial.print(imu.data.accelY, 3);
            Serial.print(imu.data.accelZ, 3);
            Serial.print(imu.data.gyroX, 3);
            Serial.print(imu.data.gyroY, 3);
            Serial.println(imu.data.gyroZ, 3);
            
        } 
    vTaskDelay(pdMS_TO_TICKS(1000));
    }   
}