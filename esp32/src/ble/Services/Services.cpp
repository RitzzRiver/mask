#include "Services.h"
#include <BLEDevice.h>
#include <BLEServer.h>
#include "config/Config.h"
#include "ble/callbacks/ServerCallbacks.h"

ServerCallbacks callbacks;

void Services::initBluetooth()
{
    BLEDevice::init("Controller");
    server = BLEDevice::createServer();
    server->setCallbacks(&callbacks);
}

void Services::createEyesService()
{
    if (server == nullptr)
        return;
    service = server->createService(SERVICE_UUID);
}

void Services::advertiseUUIDS()
{
    service->start();
    BLEDevice::getAdvertising()->addServiceUUID(SERVICE_UUID);
    BLEDevice::startAdvertising();
}