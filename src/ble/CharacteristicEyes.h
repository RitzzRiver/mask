#pragma once

#include <BLEDevice.h>
#include <BLEServer.h>

class CharacteristicEyes : public BLECharacteristicCallbacks
{
private:
    volatile uint8_t _state = 0;
    volatile bool _new = false;

public:
    void begin(BLEService *service);
    bool stateChanged();
    uint8_t state();
    void onWrite(BLECharacteristic *characteristic) override;
};