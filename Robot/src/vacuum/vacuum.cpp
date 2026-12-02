#include "vacuum/vacuum.h"
#include "locomotion/locomotion.h"

TaskHandle_t taskVacuumStartHandler;
TaskHandle_t taskVacuumStopHandler;

void setupVacuum(){
    pinMode(DIRVAC, OUTPUT);
}

void taskVacuumStart(void *params){
    //The task starts and immediately suspends itself
    vTaskSuspend(NULL); 

    while(true){
        digitalWrite(DIRVAC, HIGH);
        analogWrite(PWMVAC, VACSPEED);
        vTaskSuspend(NULL);
    }
}

void taskVacuumStop(void *params){
        //The task starts and immediately suspends itself
    vTaskSuspend(NULL); 

    while(true){
        digitalWrite(DIRVAC, HIGH);
        analogWrite(PWMVAC, 0);
        vTaskSuspend(NULL);
    }
}