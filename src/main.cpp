#include <Arduino.h>
#include <Arduino_FreeRTOS.h>

#include "tasks/Tasks.h"
#include "Config/Config.h" // <-- Suas variáveis const char* estão aqui dentro!
#include "types/SensorData.h"

#include "Drivers.h"

#include "DeviceIdentity.h"

#include "WifiManager.h"
#include "MqttManager.h"

MqttTaskConfig mqttConfig;

// Sensores
PhSensor sensorPH(PH);
CondutSensor sensorCondutividade(CONDUCTIVITY);
TemperatureSensor sensorTemperatura(TEMPERATURE);
LevelWaterSensor sensorNivelAgua(WATER);

SensorData dadosSensores;

// Wi-Fi
WifiManager wifiManager;

// MQTT
MqttManager mqttManager(wifiManager.getClient());

// Controle - Temporário
bool aquecimentoConcluido = false;
uint8_t ciclosConcluidos = 0;

//client id
String dynamicClientId = "";

void setup()
{
    Serial.begin(115200);

    // Wi-Fi
    wifiManager.begin();
    // Atualizado para usar os novos nomes do Config.h
    wifiManager.connect(CONF_SSID, CONF_PASSWORD);

    // MQTT
    mqttManager.begin();

    //recebendo o endereço mac
    dynamicClientId = generateClientId();

    // Atualizado para usar os novos nomes do Config.h e o ID dinâmico global
    mqttManager.connect(dynamicClientId.c_str(), CONF_MQTT_USER, CONF_MQTT_PASS);

    // Sensores
    sensorPH.begin();
    sensorCondutividade.begin();
    sensorTemperatura.begin();
    sensorNivelAgua.begin();

    sensorTemperatura.solicitarLeitura();
    sensorPH.iniciarLeituras();


    //Tasks
    xTaskCreate(
        sensorTask,
        "SensorTask",
        2048,
        NULL,
        1,
        NULL
    );

    xTaskCreate(
        mqttTask,
        "MqttTask",
        4096,
        &mqttConfig,
        2,
        NULL
    );

    xTaskCreate(
        networkTask,
        "NetworkTask",
        2048,
        NULL,
        2,
        NULL
    );
}

void loop()
{
}