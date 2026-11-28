# Documentação do firmware AcquaCEG

## 1. Visão geral

O firmware roda na placa **Arduino Uno R4 WiFi** e faz a leitura dos sensores conectados, organiza os valores em uma mensagem JSON e os envia para um broker MQTT. O backend AcquaCEG recebe esses dados para armazenar e apresentar em outras interfaces.

O firmware envia principalmente **leituras brutas**. Em particular, pH e condutividade são transmitidos como valores ADC; a conversão para unidades de engenharia fica a cargo do backend.

```text
Sensores → Arduino Uno R4 WiFi → Wi-Fi → Broker MQTT → Backend AcquaCEG
```

## 2. Componentes e conexões

| Sinal | Sensor/componente | Pino configurado |
|---|---|---|
| pH | PH-4502C | A1 |
| Condutividade | TDS Meter v1.0 | A0 |
| Temperatura | DS18B20 | Pino digital 2 |
| Nível de água | XKC-Y25-PNP | Pino digital 3 |

Os pinos estão definidos em `include/Pins.h`. Confira a ligação elétrica e o nível lógico do sensor de nível antes de usar uma montagem diferente: o código considera `HIGH` como “tem água” e configura esse pino como `INPUT_PULLDOWN`.

## 3. Organização do código

- `src/main.cpp`: cria os objetos dos sensores e dos gerenciadores de rede, define os tempos do ciclo e coordena `setup()` e `loop()`.
- `include/Pins.h`: associa nomes de sinais aos pinos da placa.
- `include/Config.h`: contém SSID/senha Wi-Fi, endereço e porta MQTT, tópico e credenciais do cliente.
- `lib/Firmware/Firmware.cpp`: implementa manutenção das conexões, aquisição, alternância entre sensores e publicação.
- `lib/Firmware/FirmwareContext.h`: declara os objetos e variáveis compartilhados entre os módulos do firmware.
- `lib/PhSensor/`: coleta amostras ADC do sensor de pH e calcula uma média aparada.
- `lib/CondutSensor/`: faz o mesmo para o sensor de condutividade.
- `lib/TemperatureSensor/`: controla o DS18B20 usando OneWire e DallasTemperature.
- `lib/LevelWaterSensor/`: lê o estado digital do sensor de nível.
- `lib/WfiManager/`: conecta e tenta reconectar o Wi-Fi.
- `lib/MqttManager/`: configura o cliente MQTT, reconecta e publica mensagens.
- `lib/Display/`: contém funções auxiliares para LCD I2C; atualmente não é chamado pelo fluxo principal.

## 4. Inicialização

No `setup()`, o firmware:

1. Inicia a serial em 115200 baud para mensagens de diagnóstico.
2. Inicia o Wi-Fi e espera até conseguir conectar à rede configurada.
3. Configura e tenta conectar o cliente MQTT.
4. Inicializa os quatro sensores.
5. Solicita a primeira conversão de temperatura e inicia a coleta do pH.
6. Registra o instante inicial do ciclo e começa o período de aquecimento.

A conexão inicial de Wi-Fi é bloqueante: enquanto a rede não conecta, o programa permanece esperando dentro de `WifiManager::connect()`.

## 5. Ciclo principal de aquisição

O `loop()` executa repetidamente quatro etapas: manter conexões, coletar amostras, verificar se chegou a hora de alternar o sensor e publicar quando houver um conjunto de dados pronto.

Os sensores analógicos são lidos em turnos alternados para reduzir interferência entre eles:

1. O turno começa pelo pH e dura **5 segundos**.
2. Em seguida, o turno de condutividade dura **5 segundos**.
3. Ao fim do turno de condutividade, o firmware lê temperatura e nível de água e solicita uma nova conversão de temperatura.
4. O processo volta ao pH e continua.

Durante cada turno analógico, `coletarLeituras()` tenta fazer uma leitura a cada **100 ms**, acumulando até **10 amostras**. Antes de trocar para outro ciclo do mesmo sensor, os métodos `calcularMediaADC()` descartam a maior e a menor amostra e tiram a média das oito restantes. Se ainda não houver 10 amostras, o resultado é `NAN`.

### Aquecimento

O firmware conta dois ciclos de aquecimento, atualizando o contador ao final de cada turno de condutividade. Nesse período ele ainda não publica. Depois de marcar o aquecimento como concluído, espera o próximo turno de condutividade para definir `dadosProntos`; portanto, a publicação começa após o ciclo de aquecimento e uma nova rodada de aquisição.

## 6. Leitura de temperatura e nível

O DS18B20 é configurado para conversão não bloqueante: `solicitarLeitura()` pede a conversão sem parar o restante do programa, e `lerGraus()` consulta o resultado. O código retorna `NAN` se detectar o valor de desconexão (`-127 °C`) ou o valor inicial de conversão (`85 °C`).

O nível de água é uma leitura digital. `temAgua()` retorna `true` quando o pino está no estado configurado como “com água” (por padrão, `HIGH`).

## 7. Conexão e envio MQTT

O tópico configurado atualmente é:

```text
acquaceg/devices/arduino-01/sensors/raw
```

Quando `dadosProntos` fica verdadeiro, o firmware monta uma mensagem semelhante a esta:

```json
{
  "adc_ph": 793,
  "adc_condut": 45,
  "temperature": 25.75,
  "water_level": 1
}
```

Os campos significam:

- `adc_ph`: média aparada do ADC do sensor de pH.
- `adc_condut`: média aparada do ADC do sensor de condutividade.
- `temperature`: temperatura em graus Celsius, com duas casas decimais.
- `water_level`: `1` para água detectada e `0` caso contrário.

O `MqttManager` só publica se o cliente estiver conectado. A tentativa de reconexão ao Wi-Fi e ao broker é feita em intervalos de pelo menos 5 segundos. O código também chama `mqttManager.loop()` enquanto o Wi-Fi está conectado para manter o cliente MQTT ativo.

## 8. Configuração e compilação

O projeto usa PlatformIO. O ambiente definido em `platformio.ini` é `uno_r4_wifi`, com framework Arduino e plataforma `renesas-ra`. As dependências incluem LiquidCrystal_I2C, OneWire, DallasTemperature e PubSubClient.

Antes de compilar ou gravar o firmware, confira `include/Config.h` e configure as credenciais e os dados corretos do broker. Esse arquivo contém dados de acesso; evite publicar suas credenciais em repositórios ou compartilhar cópias que as exponham. `include/Config.example.h` serve como referência de formato, mas não contém todas as definições usadas pela configuração atual.

Com o PlatformIO instalado, os comandos usuais são:

```sh
pio run -e uno_r4_wifi
pio run -e uno_r4_wifi -t upload
pio device monitor -b 115200
```

## 9. Observações sobre o estado atual

- pH e condutividade ainda não são convertidos para unidades físicas no firmware; o envio é de ADC bruto.
- Não há filtragem digital além da média aparada que remove uma amostra mínima e uma máxima.
- Se um sensor retornar `NAN`, o código atual concatena o valor diretamente no JSON. `NaN` não é um número válido no padrão JSON; o backend pode rejeitar essa mensagem. Vale validar leituras antes de publicar.
- O LCD tem funções auxiliares, mas não participa da inicialização nem do ciclo principal.
- A conexão inicial de Wi-Fi espera indefinidamente; não há limite de tentativas nessa etapa.
- O firmware não implementa armazenamento local quando a rede está indisponível.
- O tópico de status está definido na configuração, mas o fluxo atual não publica nele.

## 10. Bibliotecas principais

- **WiFiS3 / WiFiSSLClient**: conectividade Wi-Fi e cliente de rede usado pelo MQTT.
- **PubSubClient**: conexão e publicação MQTT.
- **OneWire** e **DallasTemperature**: comunicação e leitura do DS18B20.
- **LiquidCrystal_I2C**: suporte às rotinas auxiliares do LCD.

