#include "mqtt/mqttManager.h"
#include "vacuum/vacuum.h"
#include "sensors/ToF.h"

PubSubClient mqtt(client);
String clientId = "esp32-" + String((uint32_t)ESP.getEfuseMac(), HEX);
TaskHandle_t taskInitMqttHandler = NULL;
TaskHandle_t taskPublishDataHandler = NULL;
TaskHandle_t taskSendNotificationHandler = NULL;

static String startCmd = "cmd/"+ clientId + "/start";
static String stopCmd = "cmd/" + clientId + "/stop";

void taskInitMqtt(void *params)
{
  //do NOT clear the Wi-Fi bit when the wait returns
  xEventGroupWaitBits(eventGroupStartEvent, BITWIFI, pdFALSE, pdTRUE, portMAX_DELAY);

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(cmdProcessor);
  mqtt.setKeepAlive(5);

  while (!ensureMqtt())
  {
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
  Serial.println("Connected to MQTT");
  Serial.println(startCmd);

  mqtt.subscribe(startCmd.c_str());
  mqtt.subscribe(stopCmd.c_str());

  xEventGroupSetBits(eventGroupStartEvent, BITMQTT);
  vTaskDelete(NULL);
}

bool ensureMqtt() {
  if (mqtt.connected()) return true;
  const bool ok = mqtt.connect(clientId.c_str(),MQTT_USER, MQTT_PWD);
  if (ok)
  {
    Serial.printf("ClientId: %s\n", clientId.c_str());
    const char* willTopic = "/status";
    mqtt.publish(willTopic, "online", true);
  }
  return ok;
}

void cmdProcessor(char* topic, byte* payload, unsigned int len)
{
  if (strcmp(topic, startCmd.c_str()) == 0)
  {
    xEventGroupClearBits(eventGroupLocomotionEvent, (TURNING | BACKWARDS | FULLSTOP));
    xEventGroupSetBits(eventGroupLocomotionEvent, FORWARDS);
    vTaskResume(taskVacuumStartHandler);
  }
  else if (strcmp(topic, stopCmd.c_str()) == 0)
  {
            analogWrite(ENVAC, 0);
        analogWrite(18, 0);
        digitalWrite(INVAC1, LOW);
        digitalWrite(INVAC2, HIGH);
        digitalWrite(19, LOW);
        digitalWrite(23, HIGH);
    xEventGroupClearBits(eventGroupLocomotionEvent, (TURNING | BACKWARDS | FORWARDS));
    xEventGroupSetBits(eventGroupLocomotionEvent, FULLSTOP);
    vTaskResume(taskVacuumStopHandler);
  }
}

void taskMqtt(void *params)
{
  xEventGroupWaitBits(eventGroupStartEvent, BITWIFI | BITMQTT, pdFALSE, pdTRUE, portMAX_DELAY);
  for (;;)
  {
    if (!mqtt.connected())
    {
      xEventGroupClearBits(eventGroupStartEvent, BITMQTT);
      if (ensureMqtt())
      {
        mqtt.subscribe(startCmd.c_str());
        mqtt.subscribe(stopCmd.c_str());
        xEventGroupSetBits(eventGroupStartEvent, BITMQTT);
      }
      else
      {
        vTaskDelay(pdMS_TO_TICKS(1000));
      }
    }
    mqtt.loop();
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

void waitForStart() {
  xEventGroupWaitBits(
    eventGroupStartEvent,
    BITWIFI | BITMQTT,   // bits to wait for
    pdFALSE,               // don't clear them on exit (other tasks need them too)
    pdTRUE,                // wait for ALL bits, not just one
    portMAX_DELAY          // wait forever
  );
}

void taskPublishData(void *params){
  waitForStart();

    StatusData *data = (StatusData*) params;
  while (1)
  {
    JsonDocument doc;
    doc["battery"] = data->battery;
    doc["temperature"] = data->temp;
    doc["fullness"] = data->fullness;
    doc["speed"] = speed;
    char buffer[256];

    serializeJson(doc, buffer);
    mqtt.publish("telemetry/livedata", buffer, true);

    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

void taskSendNotification(void *params)
{
  waitForStart();
  Notification buff;
  while (true)
  {
      if(xQueueReceive(notificationQueue, &buff, portMAX_DELAY))
      {
          JsonDocument doc;
          doc["msg"] = buff.msg;
          char buffer[256];

          serializeJson(doc, buffer);
          mqtt.publish(buff.topic, buffer, true);
      }
      vTaskDelay(pdMS_TO_TICKS(1000));
  }
}