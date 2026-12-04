#include "sensors/ToF.h"

TaskHandle_t taskReadToFDataHandler = NULL;
VL53L0X sensor;

#define DRIFT               35
//CAUTION: MIN DISTANCE IS 40mm
#define THRESHHOLD          100

float speed = 0.0;

int prevDistance;
int currentDistance;
int iterationTime=100;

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
      prevDistance=currentDistance;
      currentDistance = sensor.readRangeContinuousMillimeters() -DRIFT;
      xSemaphoreGive(i2cMutex);
      
      if (sensor.timeoutOccurred()) {
        Serial.println("TIMEOUT");
      }

      //if running and below threshold
      // we go into turning task
      EventBits_t bits = xEventGroupGetBits(eventGroupLocomotionEvent);
      if ((currentDistance < THRESHHOLD) & ((bits & FORWARDS) == 1) )
      {
        xEventGroupClearBits(eventGroupLocomotionEvent, FORWARDS);
        angle = 0;
        randomAngle = random(30, 90);
        xEventGroupSetBits(eventGroupLocomotionEvent, TURNING);
      }
    }
    calculateSpeed(currentDistance,prevDistance,iterationTime);
    vTaskDelay(pdMS_TO_TICKS(iterationTime));
  }
}

void calculateSpeed(uint16_t current, uint16_t past, uint16_t time){
  speed=((current-past))/time;//100 ms
}