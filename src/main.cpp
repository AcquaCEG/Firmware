#include <Arduino.h>

#include "Pins.h"
#include "Config.h" // <-- Suas variáveis const char* estão aqui dentro!

#include "PhSensor.h"
#include "CondutSensor.h"
#include "TemperatureSensor.h"
#include "LevelWaterSensor.h"

#include "DeviceIdentity.h"
#include "Inicializacao.h"

#include <Firmware.h>

// Configurações
extern const unsigned long TEMPO_TURNO = 5000;
extern const unsigned long INTERVALO_LEITURA = 100;
extern const uint8_t CICLOS_AQUECIMENTO = 2;

// Controle
bool turnoPH = true;

bool aquecimentoConcluido = false;
uint8_t ciclosConcluidos = 0;

unsigned long ultimaLeitura = 0;

float ultimoPH = NAN;
float ultimaCondutividade = NAN;
float ultimaTemperatura = NAN;
bool ultimoNivelAgua = false;

bool dadosProntos = false;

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
