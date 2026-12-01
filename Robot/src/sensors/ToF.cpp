#include "sensors/ToF.h"


VL53L0X sensor;
TaskHandle_t taskReadToFDataHandler = NULL;

void setupToF() {
  //Wire.begin(); I dont know whether to begin wire again if the gyroscope already called it
  sensor.setTimeout(500);
  if (!sensor.init()) {
    Serial.println("Can't find VL53L0X");
  }
  sensor.startContinuous();
}

void taskReadToFData(void *params); {
  while(true){
    if (xSemaphoreTake(i2cMutex,portMAX_DELAY) == pdTRUE) {
      uint16_t mm = sensor.readRangeContinuousMillimeters() -35;

      if (sensor.timeoutOccurred()) {
        Serial.println("TIMEOUT");
      }else {
      Serial.printf("%u mm\n", mm);
      }
      xSemaphoreGive(i2cMutex);
    }
    vTaskDelay(pdMS_TO_TICKS(100));//random number idk what it should be but I assume we want to check the tof often enough
  }
}