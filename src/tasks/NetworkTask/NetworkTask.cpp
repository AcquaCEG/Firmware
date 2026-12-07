#include <Arduino.h>
#include <Arduino_FreeRTOS.h>

#include "NetworkTask.h"
#include "WifiManager.h"

extern WifiManager wifiManager;

void networkTask(void *pvParameters) 
{
    while(true) 
    {
        Serial.println("NetworkTask rodando!");
        //wifiManager.reconnect();

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}