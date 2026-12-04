#include "LevelWaterSensor.h"

LevelWaterSensor::LevelWaterSensor(uint8_t pino, uint8_t nivelComAgua)
    : _pino(pino), _nivelComAgua(nivelComAgua) {}

void LevelWaterSensor::begin() {
    pinMode(_pino, INPUT_PULLDOWN);   // evita o pino flutuando em 1
}

bool LevelWaterSensor::temAgua() const {
    return digitalRead(_pino) == _nivelComAgua;
}