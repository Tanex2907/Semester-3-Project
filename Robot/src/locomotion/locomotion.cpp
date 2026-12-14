#include "locomotion/locomotion.h"

TaskHandle_t taskForwardHandler = NULL;
TaskHandle_t taskBackwardHandler = NULL;
TaskHandle_t taskRotateHandler = NULL;
TaskHandle_t taskFullstopHandler = NULL;

EventGroupHandle_t eventGroupLocomotionEvent;

int randomAngle;
int rotateStuckCounter;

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
        EventBits_t uxBits = xEventGroupWaitBits(eventGroupLocomotionEvent, FORWARDS, pdFALSE, pdFALSE, portMAX_DELAY);
        TickType_t xLastWakeTime = xTaskGetTickCount();

        Serial.println("Forwards");

        digitalWrite(DIR1, HIGH);
        digitalWrite(DIR2, HIGH);
        analogWrite(PWM1, SPEED);
        analogWrite(PWM2, SPEED);

        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

void taskBackward(void *params)
{
    while (true)
    {
        xEventGroupWaitBits(eventGroupLocomotionEvent, BACKWARDS, pdFALSE, pdFALSE, portMAX_DELAY);
        const TickType_t xDuration = pdMS_TO_TICKS(2000);
        TickType_t xStartTick = xTaskGetTickCount();
        while ((xTaskGetTickCount() - xStartTick) < xDuration)
        {
            Serial.println("Backwards");

            digitalWrite(DIR1, LOW);
            digitalWrite(DIR2, LOW);
            analogWrite(PWM1, SPEED);
            analogWrite(PWM2, SPEED);
            vTaskDelay(pdMS_TO_TICKS(500));
        }

        xEventGroupClearBits(eventGroupLocomotionEvent, BACKWARDS);
        angle = 0;
        randomAngle = random(60, 90);
        xEventGroupSetBits(eventGroupLocomotionEvent, TURNING);
    }
}
void taskRotate(void *params)
{
    while (true)
    {
        xEventGroupWaitBits(eventGroupLocomotionEvent, TURNING, pdFALSE,pdFALSE, portMAX_DELAY);
        while (angle < randomAngle){
            Serial.println("Turning");
            digitalWrite(DIR1, LOW);
            digitalWrite(DIR2, HIGH);
            analogWrite(PWM1, SPEED);
            analogWrite(PWM2, SPEED);

            rotateStuckCounter++;
            if(rotateStuckCounter == 30)
            {
                //FUCK THIS SHTI REFACTOR THIS IT SHOULDNT HAVE TO BE LIKE THIS
                randomAngle = 0;
                rotateStuckCounter = 0;
                notifyStuck();
                xEventGroupClearBits(eventGroupLocomotionEvent, TURNING);
                xEventGroupSetBits(eventGroupLocomotionEvent, FULLSTOP);
            }
            vTaskDelay(pdMS_TO_TICKS(500));
        }
        EventBits_t bits = xEventGroupGetBits(eventGroupLocomotionEvent);
        if(bits == 0x00000004)
        {
            rotateStuckCounter = 0;
            //AFter turning is done we want to return back to the homeland
            xEventGroupClearBits(eventGroupLocomotionEvent, TURNING);
            xEventGroupSetBits(eventGroupLocomotionEvent, FORWARDS);
        }
    }
}

void taskFullstop(void *params)
{
    while (true)
    {
        xEventGroupWaitBits(eventGroupLocomotionEvent, FULLSTOP, pdFALSE, pdFALSE, portMAX_DELAY);

        Serial.println("Stopped");
        analogWrite(PWM1, 0);
        analogWrite(PWM2, 0);

        vTaskDelay(pdMS_TO_TICKS(5000));
    }   
}
