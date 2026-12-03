#ifndef MQTT_TASK_H
#define MQTT_TASK_H

struct MqttTaskConfig
{
    const char* clientId;
};

void mqttTask(void *pvParameters);

#endif