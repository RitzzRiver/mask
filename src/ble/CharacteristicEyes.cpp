#include "CharacteristicEyes.h"
#include "config/Config.h"
#include "hardware/tft/EyeState.h"

void CharacteristicEyes::begin(BLEService *service)
{
    BLECharacteristic *characteristic = service->createCharacteristic(
        CHARACTERISTIC_EYES_UUID,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE_NR);
    characteristic->setCallbacks(this);
    uint8_t initial = 0;
    characteristic->setValue(&initial, 1);
};

void CharacteristicEyes::onWrite(BLECharacteristic *characteristic)
{
    auto data = characteristic->getValue();
    if (data.length() != 1)
        return;

    uint8_t value = (uint8_t)data[0];
    if (value >= eyeState::COUNT)
        return;

    _state = (uint8_t)data[0];
    _new = true;
};

bool CharacteristicEyes::stateChanged()
{
    bool result = _new;
    _new = false;
    return result;
}

uint8_t CharacteristicEyes::state()
{
    return _state;
}