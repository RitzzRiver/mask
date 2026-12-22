#include "Hardware.h"
#include "config/Config.h"

Hardware::Hardware() : _tftl(TFT_CS_L, TFT_DC, -1),
                       _tftr(TFT_CS_R, TFT_DC, -1) {}

void Hardware::initScreenPins()
{
    pinMode(TFT_CS_L, OUTPUT);
    digitalWrite(TFT_CS_L, HIGH);
    pinMode(TFT_CS_R, OUTPUT);
    digitalWrite(TFT_CS_R, HIGH);

    _resetTFT();
}

void Hardware::initEyesScreens()
{
    tftl().init(SCREEN_SIZE_X, SCREEN_SIZE_Y);
    tftr().init(SCREEN_SIZE_X, SCREEN_SIZE_Y);
    tftl().setRotation(1);
    tftr().setRotation(1);
}

void Hardware::_resetTFT()
{
    pinMode(TFT_RST, OUTPUT);
    digitalWrite(TFT_RST, HIGH);
    delay(10);
    digitalWrite(TFT_RST, LOW);
    delay(20);
    digitalWrite(TFT_RST, HIGH);
    delay(150);
}

Adafruit_ST7789 &Hardware::tftl() { return _tftl; }
Adafruit_ST7789 &Hardware::tftr() { return _tftr; }