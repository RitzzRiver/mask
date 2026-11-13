#pragma once
#include <Adafruit_ST7789.h>

class Eyes
{
private:
    Adafruit_ST7789 &_eye_L;
    Adafruit_ST7789 &_eye_R;

public:
    Eyes(Adafruit_ST7789 &tftl, Adafruit_ST7789 &tftr);
    void NormalBlinking(uint16_t blinkDelay);
};