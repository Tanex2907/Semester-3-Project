#include "vacuum/vacuum.h"
#include "locomotion/locomotion.h"

TaskHandle_t taskVacuumStartHandler;
TaskHandle_t taskVacuumStopHandler;

void setupVacuum(){
    pinMode(ENVAC, OUTPUT);
    pinMode(INVAC1, OUTPUT);
    pinMode(INVAC2, OUTPUT);
}

void taskVacuumStart(void *params){
    //The task starts and immediately suspends itself
    vTaskSuspend(NULL); 

    while(true){
        analogWrite(ENVAC, 180);
        digitalWrite(INVAC1, HIGH);
        digitalWrite(INVAC2, LOW);
        vTaskSuspend(NULL);
    }
}

void taskVacuumStop(void *params){
        //The task starts and immediately suspends itself
    vTaskSuspend(NULL); 

    while(true){
        analogWrite(ENVAC, 0);
        digitalWrite(INVAC1, HIGH);
        digitalWrite(INVAC2, LOW);

        vTaskSuspend(NULL);
    }
}