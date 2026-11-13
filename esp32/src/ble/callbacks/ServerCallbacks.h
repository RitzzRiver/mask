#pragma once
#include <BLEServer.h>

class ServerCallbacks : public BLEServerCallbacks
{
public:
    void onConnect(BLEServer *server) override;
    void onDisconnect(BLEServer *server) override;
};