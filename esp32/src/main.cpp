#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include "initializers/Hardware.h"
#include "eyes/Eyes.h"
// #include "ble/characteristics/CharacteristicEyes.h"
// #include "ble/Services/Services.h"

Hardware hardware;
Eyes eyes(hardware.tftl(), hardware.tftr());
// Services services;

void setup()
{
    Serial.begin(115200);

    hardware.initScreenPins();
    hardware.initEyesScreens();
    // services.initBluetooth();
    // services.createEyesService();
    // services.advertiseUUIDS();
}

void loop()
{
    eyes.NormalBlinking(1000);

    //     if (led.changed())
    //     {
    //         rgbLedWrite(LED_PIN, led.red(), led.green(), led.blue());
    //     }

    //     if (eyes.changed())
    //     {
    //         rgbLedWrite(97, 0, 0, 100);
    //         delay(1000);
    //         rgbLedWrite(97, 0, 0, 0);
    //         delay(500);

    //         Serial.printf("Changed to: %d\n", eyes.value());
    //     }
}