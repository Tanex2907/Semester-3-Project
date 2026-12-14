#include "notification/notification.h"

#define QUEUESIZE           2

QueueHandle_t notificationQueue =xQueueCreate(QUEUESIZE, sizeof(Notification));

void notify(char* topic, char* msg)
{
    Notification n = {topic, msg}; 
    xQueueSend(notificationQueue, &n, pdMS_TO_TICKS(10));
}

void notifyStuck()
{
    Notification n = {"notification", "Help stepdad, Im stuck!"};
    xQueueSend(notificationQueue, &n, pdMS_TO_TICKS(10));
}