#include <Arduino.h>
#include <Arduino_FreeRTOS.h>

#include "NetworkTask.h"
#include "WfiManager/WifiManager.h"

extern WifiManager wifiManager;

void networkTask(void *pvParameters) 
{
    while(true) 
    {
        wifiManager.reconnect();

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}