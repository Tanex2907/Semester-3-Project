#include "sensors/ToF.h"

TaskHandle_t taskReadToFDataHandler = NULL;
VL53L0X sensor;

void setupToF()
{
    sensor.setTimeout(500);
    if (!sensor.init()) {
        Serial.println("Can't find VL53L0X");
    }
    sensor.startContinuous();
}

void taskReadToFData(void *params){
  while(true){
    if (xSemaphoreTake(i2cMutex,portMAX_DELAY) == pdTRUE) {
      uint16_t mm = sensor.readRangeContinuousMillimeters() -35;
      xSemaphoreGive(i2cMutex);
      if (sensor.timeoutOccurred()) {
        Serial.println("TIMEOUT");
      }else {
      Serial.printf("%u mm\n", mm);
      }
      
    }
    vTaskDelay(pdMS_TO_TICKS(100));//random number idk what it should be but I assume we want to check the tof often enough
  }
}