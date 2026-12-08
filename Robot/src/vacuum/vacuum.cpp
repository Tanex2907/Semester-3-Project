#include "vacuum/vacuum.h"
#include "locomotion/locomotion.h"

TaskHandle_t taskVacuumStartHandler;
TaskHandle_t taskVacuumStopHandler;

void setupVacuum(){
    pinMode(ENVAC, OUTPUT);
    pinMode(INVAC1, OUTPUT);
    pinMode(INVAC2, OUTPUT);
    pinMode(18, OUTPUT);
    pinMode(19, OUTPUT);
    pinMode(23, OUTPUT);
}

void taskVacuumStart(void *params){
    //The task starts and immediately suspends itself
    vTaskSuspend(NULL); 

    while(true){
        analogWrite(ENVAC, 250);
        analogWrite(18, 250);
        digitalWrite(INVAC1, LOW);
        digitalWrite(INVAC2, HIGH);
        digitalWrite(19, LOW);
        digitalWrite(23, HIGH);
        vTaskSuspend(NULL);
    }
}

void taskVacuumStop(void *params){
        //The task starts and immediately suspends itself
    vTaskSuspend(NULL); 

    while(true){
        analogWrite(ENVAC, 0);
        analogWrite(18, 0);
        digitalWrite(INVAC1, LOW);
        digitalWrite(INVAC2, HIGH);
        digitalWrite(19, LOW);
        digitalWrite(23, HIGH);

        vTaskSuspend(NULL);
    }
}