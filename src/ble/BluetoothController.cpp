#include <BLEDevice.h>
#include <BLEServer.h>
#include "ble/BluetoothController.h"
#include "config/Config.h"

void BluetoothController::init()
{
    BLEDevice::init(DEVICE_NAME);
    server(BLEDevice::createServer());
    server()->setCallbacks(this);
}

void BluetoothController::onConnect(BLEServer *server)
{
    Serial.println("Connected Client");
}

void BluetoothController::onDisconnect(BLEServer *server)
{
    Serial.println("Client disconnected...");
    Serial.println("reanuncing...");
    BLEDevice::startAdvertising();
}

void BluetoothController::createServices()
{
    if (service() != nullptr)
        return;

    service(server()->createService(SERVICE_UUID));
    _characteristicEyes.begin(service());
}

void BluetoothController::advertiseUUIDS()
{
    service()->start();
    BLEDevice::getAdvertising()->addServiceUUID(SERVICE_UUID);
    BLEDevice::startAdvertising();
}

BLEServer *BluetoothController::server() { return _server; }
void BluetoothController::server(BLEServer *server) { _server = server; }
BLEService *BluetoothController::service() { return _service; }

void BluetoothController::service(BLEService *service) { _service = service; }
CharacteristicEyes &BluetoothController::characteristicEyes() { return _characteristicEyes; }