#include "limitSwitch/limit.h"

void setupLimitSwitches()
{
    pinMode(PIN_LIMIT, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(PIN_LIMIT), isrRecognizeHit, FALLING);
}

/**
 * If the Limit switch is pressed, then we always want to go backwards.
 * This turns on the Event Backwards
 * @see Locomotion for eventgroup
 */
void isrRecognizeHit()
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    BaseType_t xResult;

    xEventGroupClearBitsFromISR(eventGroupLocomotionEvent, (FORWARDS | TURNING));
    xResult = xEventGroupSetBitsFromISR(eventGroupLocomotionEvent, BACKWARDS, &xHigherPriorityTaskWoken);

    if(xResult != pdFAIL)
    {
        portYIELD_FROM_ISR(pdTRUE);
    }
}