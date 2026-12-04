#include <Arduino.h>

#include "PublisherSevice.h"
#include "types/SensorData.h"
#include "MqttManager/MqttManager.h"

extern MqttManager mqttManager;
extern SensorData dados;

void publicarDados()
{
    String payload = "{";

    payload += "\"ph\":";
    payload += dados.ph;

    payload += ",\"condutividade\":";
    payload += dados.condut;

    payload += ",\"temperatura\":";
    payload += dados.temperature;

    payload += ",\"nivelAgua\":";
    payload += dados.waterLevel ? "true" : "false";

    payload += "}";


    mqttManager.publish(
        payload.c_str(),
        "acquaceg/devices/sensors"
    );
}