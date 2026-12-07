#include <Arduino.h>
#include "GeracaoTopico.h"

String gerarTopicoSensores(String dynamicClientId)
{
    return "acquaceg/devices/" + dynamicClientId + "/sensors/raw";
}