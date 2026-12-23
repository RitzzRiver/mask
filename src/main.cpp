#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include "hardware/Hardware.h"
#include "hardware/tft/Eyes.h"
#include "hardware/tft/EyeState.h"
#include "ble/BluetoothController.h"

Hardware hardware;
Eyes eyes(hardware.tftl(), hardware.tftr());
BluetoothController BLEControl;
uint8_t actualState;

void setup()
{
    Serial.printf("booting up...   ");
    Serial.begin(115200);
    Serial.printf("OK.\n");

    Serial.printf("initializing hardware...   ");
    hardware.initScreenPins();
    hardware.initEyesScreens();
    Serial.printf("OK.\n");

    Serial.printf("initializing BLE...   ");
    BLEControl.init();
    BLEControl.createServices();
    BLEControl.advertiseUUIDS();
    Serial.printf("OK.\n");
}

void loop()
{
    if (BLEControl.characteristicEyes().stateChanged())
    {
        uint8_t state = BLEControl.characteristicEyes().state();
        char *status = eyeStateName(state);
        Serial.printf("status changed to: %s\n", status);

        if (state >= eyeState::COUNT)
            return;
        eyes.state(state);
    }
    eyes.changeEyesExpression();
}