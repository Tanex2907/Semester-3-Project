#include "sensors/collector.h"

#define SENSOR_PIN 33
int blockedCounter = 0;
bool isSent;

TaskHandle_t taskReadCollectorHandler = NULL;

void setupCollector()
{
    pinMode(SENSOR_PIN, INPUT_PULLUP);
}

void taskReadCollector(void *params)
{
    while (true)
    {
        if(digitalRead(SENSOR_PIN) == LOW)
        {
            blockedCounter++;
        } else {
            blockedCounter = 0;
            isSent = false;
        }

        if(blockedCounter >= 10)
        {
            if(!isSent)
            {
                notify("notification", "Full my boy");
                isSent = true;
            }
            xEventGroupClearBits(eventGroupLocomotionEvent, (TURNING | BACKWARDS | FORWARDS));
            xEventGroupSetBits(eventGroupLocomotionEvent, FULLSTOP);
        }
        Serial.printf("Full counter: %d \n", blockedCounter);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}