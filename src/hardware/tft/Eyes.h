#pragma once
#include <Adafruit_ST7789.h>
#include "hardware/tft/EyeState.h"
class Eyes
{
private:
    Adafruit_ST7789 &_eye_L;
    Adafruit_ST7789 &_eye_R;
    volatile uint8_t _state = eyeState::NEUTRAL;

public:
    Eyes(Adafruit_ST7789 &tftl, Adafruit_ST7789 &tftr);
    void NeutralBlinking();
    Adafruit_ST7789 eye_L();
    Adafruit_ST7789 eye_R();
    uint8_t state();
    void state(uint8_t state);
    void changeEyesExpression();
};
