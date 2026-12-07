#include <Arduino.h>
#include <Arduino_FreeRTOS.h>

#include "SensorTask.h"
#include "types/SensorData.h"
#include "Drivers.h"

extern PhSensor ph;
extern CondutSensor condut;
extern TemperatureSensor temperature;
extern LevelWaterSensor level;

extern SensorData dadosSensores;

void sensorTask(void *pvParameters) 
{
    while(true)
    {
        Serial.println("SensorTask rodando!");
        /*
        dadosSensores.ph = ph.coletarAmostra();

        vTaskDelay(pdMS_TO_TICKS(200));

        dadosSensores.condut = condut.coletarAmostra();

        vTaskDelay(pdMS_TO_TICKS(200));

        dadosSensores.temperature = temperature.lerTemperatura();

        vTaskDelay(pdMS_TO_TICKS(200));

        dadosSensores.waterLevel = level.temAgua();
        */

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}