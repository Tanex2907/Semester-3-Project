#include <Arduino.h>
#include "wifi/wifiManager.h"
#include "mqtt/mqttManager.h"
#include "sensors/temperature.h"
#include "data/status.h"
#include "sensors/battery.h"
#include "sensors/capacity.h"
#include "locomotion/locomotion.h"
#include "limitSwitch/limit.h"
#include "gate.h"
#include "i2c/i2cManager.h"
#include "sensors/gyro.h"
#include "sensors/ToF.h"
#include "vacuum/vacuum.h"
#include "sensors/collector.h"

#define NETWORK_CORE      0
#define APP_CORE          1

static StatusData data = {
  0,
  0,
  0
};

void setup()
{
  Serial.begin(115200);
  setup_i2c();

  //Event Groups
  eventGroupStartEvent = xEventGroupCreate();
  eventGroupLocomotionEvent = xEventGroupCreate();

  String clientId = "esp32-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  Serial.println(clientId);

  //Setting up interrupts
  setupLimitSwitches();
  setupLocomotion();
  setupVacuum();
  setupGate();
  setupCollector();
  pinMode(39, ANALOG);
  analogSetAttenuation(ADC_2_5db);

  //Sensors
  //setupGyro();
  //setupToF();

  //Networking tasks
  xTaskCreatePinnedToCore(taskInitMqtt, "INIT MQTT", 4096, NULL, 1, &taskInitMqttHandler, NETWORK_CORE);
  xTaskCreatePinnedToCore(taskInitWifi, "INIT WIFI", 4096, NULL, 1, &taskInitWifiHandler, NETWORK_CORE);
  xTaskCreatePinnedToCore(taskPublishData, "PUB DATA", 3096, &data, 3, &taskPublishDataHandler, NETWORK_CORE);
  xTaskCreatePinnedToCore(taskMqtt, "Timer for mqttt", 2048, NULL, 2, NULL, NETWORK_CORE);
  xTaskCreatePinnedToCore(taskSendNotification, "Notify", 3096, NULL, 20,&taskSendNotificationHandler, NETWORK_CORE);
  
  //App tasks

  //Sensor tasks for general telemetry
  xTaskCreatePinnedToCore(taskReadTemperature, "TEMP READ", 1048, &data, 10, &taskReadTemperatureHandler, APP_CORE);
  xTaskCreatePinnedToCore(taskReadBattery, "TEMP READ", 3048, &data, 10, &taskReadBatteryHandler, APP_CORE);
  xTaskCreatePinnedToCore(taskReadCapacity, "TEMP READ", 1048, &data, 10, &taskReadCapacityHandler, APP_CORE);
  xTaskCreatePinnedToCore(taskReadCollector, "Collector IR", 3048, NULL, 10, &taskReadCollectorHandler, APP_CORE);

  //ToF
  //xTaskCreatePinnedToCore(taskReadToFData, "ToF Distance", 2048, NULL, 17, &taskReadToFDataHandler, APP_CORE);


  //BMI
  //xTaskCreatePinnedToCore(taskReadGyroData, "Gyro((s) kebab)", 2048, NULL, 17, &taskReadGyroDataHandler, APP_CORE);

  //Locomotion Tasks
  //xTaskCreatePinnedToCore(taskForward, "Forwards", 1048, NULL, 5, &taskForwardHandler, APP_CORE);
  //xTaskCreatePinnedToCore(taskBackward, "Backwards on interrupt", 1048, NULL, 5, &taskBackwardHandler, APP_CORE);
  //xTaskCreatePinnedToCore(taskRotate, "Rotate", 1048, NULL, 5, &taskRotateHandler, APP_CORE);
  //xTaskCreatePinnedToCore(taskFullstop, "Full Stop", 1048, NULL, 24, &taskFullstopHandler, APP_CORE);
  
  //Vacuum Tasks
  xTaskCreatePinnedToCore(taskVacuumStart,"Starts Vacuum", 1048,NULL,10, &taskVacuumStartHandler,APP_CORE);
  xTaskCreatePinnedToCore(taskVacuumStop,"Stops Vacuum", 1048,NULL,10, &taskVacuumStopHandler,APP_CORE);
}

void loop()
{
  //Do nothing here
}

