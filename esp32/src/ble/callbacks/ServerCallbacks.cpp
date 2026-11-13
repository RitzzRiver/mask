
#include "ServerCallbacks.h"

void ServerCallbacks::onConnect(BLEServer *server)
{
    Serial.println("Connected Client");
}

void ServerCallbacks::onDisconnect(BLEServer *server)
{
    Serial.println("Client disconnected...");
    Serial.println("reanuncing...");
    BLEDevice::startAdvertising();
}