#include <Arduino.h>

#include "PhSensor.h"
#include "CondutSensor.h"
#include "TemperatureSensor.h"
#include "LevelWaterSensor.h"

#include "DeviceIdentity.h"
#include "Inicializacao.h"

#include <Firmware.h>

String dynamicClientId = "";

void setup()
{
    Serial.begin(115200);

    dynamicClientId = gerarClientId();

    Inicializar(dynamicClientId);
}

void loop()
{
    manterConexoes(dynamicClientId.c_str());

    coletarLeituras();

    alternarTurnos();

    // Lembre-se de usar a variável `topico_pub` dentro do seu gerenciador/função de publicação!
    publicarDados();
}
