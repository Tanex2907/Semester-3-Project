#pragma once

#include <Arduino.h>
#include "notification/notification.h"
#include "locomotion/locomotion.h"

extern TaskHandle_t taskReadCollectorHandler;

void setupCollector();
void taskReadCollector(void *params);