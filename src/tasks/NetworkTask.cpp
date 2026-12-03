#include <Arduino.h>
#include <Arduino_FreeRTOS.h>

#include "WfiManager/WifiManager.h"

extern WifiManager wifi;

void wifiTask(void *pvParameters) 
{
    while(true) 
    {
        wifi.reconnect();

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}