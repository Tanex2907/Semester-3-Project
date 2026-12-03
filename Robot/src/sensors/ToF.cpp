#include "sensors/ToF.h"

TaskHandle_t taskReadToFDataHandler = NULL;
VL53L0X sensor;

#define DRIFT               35
//CAUTION: MIN DISTANCE IS 40mm
#define THRESHHOLD          100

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
      uint16_t mm = sensor.readRangeContinuousMillimeters() -DRIFT;
      xSemaphoreGive(i2cMutex);
      if (sensor.timeoutOccurred()) {
        Serial.println("TIMEOUT");
      }

      //if running and below threshold
      // we go into turning task
      EventBits_t bits = xEventGroupGetBits(eventGroupLocomotionEvent);
      if ((mm < THRESHHOLD) & ((bits & FORWARDS) == 1) )
      {
        xEventGroupClearBits(eventGroupLocomotionEvent, FORWARDS);
        xEventGroupSetBits(eventGroupLocomotionEvent, TURNING);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}