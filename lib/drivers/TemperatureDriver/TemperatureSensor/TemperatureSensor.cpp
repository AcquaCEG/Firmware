#include "TemperatureSensor.h"

TemperatureSensor::TemperatureSensor(uint8_t pino)
    : _oneWire(pino),
      _sensor(&_oneWire)
{
}

void TemperatureSensor::begin()
{
    _sensor.begin();

    // Utiliza conversão assíncrona
    _sensor.setWaitForConversion(false);
}

void TemperatureSensor::solicitarLeitura()
{
    _sensor.requestTemperatures();
}

bool TemperatureSensor::leituraConcluida()
{
    return _sensor.isConversionComplete();
}

float TemperatureSensor::lerTemperatura()
{
    return _sensor.getTempCByIndex(0);
}