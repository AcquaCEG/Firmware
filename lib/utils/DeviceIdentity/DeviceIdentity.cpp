#include "DeviceIdentity.h"
#include <WiFiS3.h>

String generateClientId()
{
    uint8_t mac[6];
    WiFi.macAddress(mac);

    String clientId = "Arduino-";

    for(int i = 0; i < 6; i++)
    {
        if(mac[i] < 0x10)
            clientId += "0";

        clientId += String(mac[i], HEX);
    }

    clientId.toUpperCase();

    return clientId;
}