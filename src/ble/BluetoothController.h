#pragma once
#include <BLEServer.h>
#include <BLEService.h>
#include "ble/CharacteristicEyes.h"

class BluetoothController : public BLEServerCallbacks
{
private:
    BLEServer *_server = nullptr;
    BLEService *_service = nullptr;
    CharacteristicEyes _characteristicEyes;

public:
    void init();
    BLEServer *server();
    BLEService *service();
    CharacteristicEyes &characteristicEyes();
    void createServices();
    void advertiseUUIDS();

    void onConnect(BLEServer *server) override;
    void onDisconnect(BLEServer *server) override;

    void service(BLEService *service);
    void server(BLEServer *server);
};
