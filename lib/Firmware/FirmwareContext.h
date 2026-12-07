#ifndef FIRMWARE_CONTEXT_H
#define FIRMWARE_CONTEXT_H

#include <Arduino.h>

#include <PhSensor.h>
#include <CondutSensor.h>
#include <TemperatureSensor.h>
#include <LevelWaterSensor.h>

#include <WifiManager.h>
#include <MqttManager.h>

// ======================
// Objetos
// ======================

extern PhSensor sensorPH;
extern CondutSensor sensorCondutividade;
extern SensorTemperatura sensorTemperatura;
extern SensorNivelAgua sensorNivelAgua;

extern WifiManager wifiManager;
extern MqttManager mqttManager;

// ======================
// Configurações
// ======================

extern const unsigned long TEMPO_TURNO;
extern const unsigned long INTERVALO_LEITURA;
extern const uint8_t CICLOS_AQUECIMENTO;

// ======================
// Controle
// ======================

bool turnoPH = true;

bool aquecimentoConcluido = false;
uint8_t ciclosConcluidos = 0;

unsigned long ultimaLeitura = 0;
unsigned long inicioTurno = 0;

extern String dynamicClientId;

float ultimoPH = NAN;
float ultimaCondutividade = NAN;
float ultimaTemperatura = NAN;
bool ultimoNivelAgua = false;

bool dadosProntos = false;

#endif