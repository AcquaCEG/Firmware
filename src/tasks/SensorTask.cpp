#include <Arduino.h>
#include <Arduino_FreeRTOS.h>

#include "types/SensorData.h"
#include "Drivers.h"

extern PhSensor ph;
extern CondutSensor condut;
extern TemperatureSensor temperature;
extern LevelWaterSensor level;

extern SensorData dados;

void sensorTask(void *pvParameters) 
{
    while(true)
    {
        dados.ph = ph.coletarAmostra();

        vTaskDelay(pdMS_TO_TICKS(200));

        dados.condut = condut.coletarAmostra();

        vTaskDelay(pdMS_TO_TICKS(200));

        dados.temperature = temperature.lerTemperatura();

        vTaskDelay(pdMS_TO_TICKS(200));

        dados.waterLevel = level.temAgua();

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}