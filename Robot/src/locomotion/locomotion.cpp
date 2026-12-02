#include "locomotion/locomotion.h"

TaskHandle_t taskForwardHandler = NULL;
TaskHandle_t taskBackwardHandler = NULL;
EventGroupHandle_t eventGroupLocomotionEvent;

void setupLocomotion()
{
    pinMode(DIR1, OUTPUT);
    pinMode(DIR2, OUTPUT);
}

void taskForward(void *params)
{
    const TickType_t xFrequency = pdMS_TO_TICKS(1000);

    while (true)
    {
        analogWrite(PWM1, 0);
        analogWrite(PWM2, 0);
        EventBits_t uxBits = xEventGroupWaitBits(eventGroupLocomotionEvent, BITSTART, pdFALSE, pdTRUE, portMAX_DELAY);
        if ((uxBits & BITHIT) == 0)
        {
            TickType_t xLastWakeTime = xTaskGetTickCount();

            //Enable pins set direction for Motors
            digitalWrite(DIR1, HIGH);
            digitalWrite(DIR2, HIGH);
            analogWrite(PWM1, 50);
            analogWrite(PWM2, 50);

            vTaskDelayUntil( &xLastWakeTime, xFrequency );
        }
    }  
}

//Executed when the limit switch is pressed
void taskBackward(void *params)
{
    while (true)
    {
        xEventGroupWaitBits(eventGroupLocomotionEvent, BITHIT, pdFALSE, pdTRUE, portMAX_DELAY);
        const TickType_t xDuration = pdMS_TO_TICKS(2000);
        TickType_t xStartTick = xTaskGetTickCount();
        while ((xTaskGetTickCount() - xStartTick) < xDuration)
        {
            digitalWrite(DIR1, LOW);
            digitalWrite(DIR2, LOW);
            analogWrite(PWM1, 50);
            analogWrite(PWM2, 50);
            vTaskDelay(pdMS_TO_TICKS(500));
        }

        xEventGroupClearBits(eventGroupLocomotionEvent, BITHIT);
    }
}