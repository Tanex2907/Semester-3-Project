#include "sensors/battery.h"

TaskHandle_t taskReadBatteryHandler = NULL;
#define SHUNT     0.005

//ADC factor
#define FACTOR    (3.3 / 1023)
//Gain of the op-amp, in our case is 100 afaik
#define GAIN      100

float totalCoulombs = 0.0f;
float current;
float voltage;
float shuntVoltage;
unsigned long currentMillis;
unsigned long startMillis;
const int period = 1000;

float maxCapacity = 2.6;// 2.6Ah is what our battery has at maximum
float totalAmphrs;

int counter;
float measurements[20];
float avg;


void taskReadBattery(void *params)
{
    waitForStart();

    StatusData *data = (StatusData*) params;
    while (1)
    {
        int rawMilli = analogReadMilliVolts(39);

        voltage = rawMilli / 1000.0;
        shuntVoltage = voltage / GAIN; 
        current = shuntVoltage / SHUNT;

        totalCoulombs += current;
        totalAmphrs = totalCoulombs / 3600;

        measurements[counter] = current;

        if(counter == 19)
        {
            counter = 0;
            for (int i = 0; i < 19; i++)
            {
                avg += measurements[i];
            }
            avg = avg / 19.0;
        }

        counter++;

        data->battery = avg;

        vTaskDelay(pdMS_TO_TICKS(50));
    }    
}






// Alternatively we can calculate a calibration factor
// Calibration factor = (reading in multimeter / analogRead value of Arduino )
// Then we just multiply our raw value with the calibrationFactor to get our current
//we just need to test against set loads and see what kind of current we measure and what our raw value is

int getBatteryPercentage();

int getBatteryPercentage()
{
  return (int)(((maxCapacity - totalAmphrs) / maxCapacity) * 100);
}