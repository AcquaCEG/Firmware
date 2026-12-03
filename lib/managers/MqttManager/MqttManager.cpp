#include "MqttManager.h"

MqttManager::MqttManager(Client& wifiClient)
    : _client(wifiClient)
{
}

void MqttManager::begin()
{
    _client.setServer(_host, _port);
}

bool MqttManager::connect(const char* clientId, const char* username, const char* password)
{
    Serial.println("Conectando ao broker MQTT...");

    if (_client.connect(clientId, username, password))
    {
        Serial.println("Broker conectado.");
        return true;
    }

    Serial.print("Erro MQTT: ");
    Serial.println(_client.state());

    return false;
}

bool MqttManager::isConnected()
{
    return _client.connected();
}

void MqttManager::reconnect(const char* clientId, const char* username, const char* password)
{
    if (_client.connected())
        return;

    static unsigned long ultimaTentativa = 0;

    if (millis() - ultimaTentativa >= 5000)
    {
        ultimaTentativa = millis();
        connect(clientId, username, password);
    }
}

void MqttManager::loop()
{
    _client.loop();
}

bool MqttManager::publish(const char* payload, const char* topic)
{
    if (!_client.connected())
        return false;
        
    return _client.publish(topic, payload);
}