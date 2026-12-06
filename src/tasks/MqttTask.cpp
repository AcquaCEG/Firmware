#include <Arduino.h>
#include <Arduino_FreeRTOS.h>

#include "MqttManager/MqttManager.h"
#include "MqttTask.h"

#include "services/PublisherSevice.h"

extern MqttManager mqttManager;

void mqttTask(void *pvParameters)
{
    MqttTaskConfig* config =
        static_cast<MqttTaskConfig*>(pvParameters);

    while (true)
    {
        mqttManager.reconnect(
            config->clientId,
            MQTT_USERNAME,
            MQTT_PASSWORD
        );

        if (mqttManager.isConnected())
        {
            mqttManager.loop();

            publicarDados();
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}