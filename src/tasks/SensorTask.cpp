#include <Arduino.h>
#include <Arduino_FreeRTOS.h>

#include "Drivers.h"

extern PhSensor ph;
extern CondutSensor condut;
extern TemperatureSensor temperature;
extern LevelWaterSensor level;

void sensorTask(void *pvParameters) 
{
    while(true)
    {
        ph.coletarAmostra();

        vTaskDelay(pdMS_TO_TICKS(200));

        condut.coletarAmostra();

        vTaskDelay(pdMS_TO_TICKS(200));

        temperature.lerTemperatura();

        vTaskDelay(pdMS_TO_TICKS(200));

        level.temAgua();

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}