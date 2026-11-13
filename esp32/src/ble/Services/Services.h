#pragma once
#include <BLEService.h>
#include <BLEServer.h>

class Services
{
private:
    BLEService *service = nullptr;
    BLEServer *server = nullptr;

public:
    void initBluetooth();
    void createEyesService();
    void advertiseUUIDS();
};
