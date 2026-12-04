#pragma once

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

class TemperatureSensor
{
public:
    explicit TemperatureSensor(uint8_t pino);

    void begin();

    void solicitarLeitura();

    bool leituraConcluida();

    float lerTemperatura();

private:
    OneWire _oneWire;
    DallasTemperature _sensor;
};