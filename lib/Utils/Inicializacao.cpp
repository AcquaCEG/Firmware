#include "PhSensor.h"
#include "CondutSensor.h"
#include "TemperatureSensor.h"
#include "LevelWaterSensor.h"

#include "WifiManager.h"
#include "MqttManager.h"

#include "Pins.h"
#include "Config.h"

PhSensor sensorPH(PH);
CondutSensor sensorCondutividade(CONDUCTIVITY);
SensorTemperatura sensorTemperatura(TEMPERATURE);
SensorNivelAgua sensorNivelAgua(WATER);

WifiManager wifiManager;

MqttManager mqttManager(wifiManager.getClient());

unsigned long inicioTurno = 0;

void Inicializar(String dynamicClientId) {

    wifiManager.begin();
    mqttManager.begin();

    wifiManager.connect(CONF_SSID, CONF_PASSWORD);
    mqttManager.connect(dynamicClientId.c_str(), CONF_MQTT_USER, CONF_MQTT_PASS);

    sensorPH.begin();
    sensorCondutividade.begin();
    sensorTemperatura.begin();
    sensorNivelAgua.begin();

    sensorTemperatura.solicitarLeitura();
    sensorPH.iniciarLeituras();

    inicioTurno = millis();

    Serial.println("Iniciando aquecimento...");
}