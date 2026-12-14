#pragma once

#include <Arduino.h>
#include "mqtt/mqttManager.h"

extern QueueHandle_t notificationQueue;

typedef struct
{
    char* topic;
    char* msg;
}Notification;

void notify(char* topic, char* msg);
void notifyStuck();
