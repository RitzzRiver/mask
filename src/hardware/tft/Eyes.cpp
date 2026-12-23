#include <Adafruit_ST7789.h>
#include <SPI.h>
#include "assets/eye_open.h"
#include "assets/eye_closed.h"
#include "hardware/tft/Eyes.h"
#include "Eyes.h"

Eyes::Eyes(Adafruit_ST7789 &tftl, Adafruit_ST7789 &tftr)
    : _eye_L(tftl), _eye_R(tftr) {};

void Eyes::NeutralBlinking()
{
    constexpr const uint16_t blinkDelay = 1000;
    eye_L().drawRGBBitmap(0, 0, (uint16_t *)eye_open, EYE_OPEN_W, EYE_OPEN_H);
    eye_R().drawRGBBitmap(0, 0, (uint16_t *)eye_open, EYE_OPEN_W, EYE_OPEN_H);
    delay(blinkDelay);
    eye_L().drawRGBBitmap(0, 0, (uint16_t *)eye_closed, EYE_CLOSED_W, EYE_CLOSED_H);
    eye_R().drawRGBBitmap(0, 0, (uint16_t *)eye_closed, EYE_CLOSED_W, EYE_CLOSED_H);
    delay(blinkDelay);
};

Adafruit_ST7789 Eyes::eye_L() { return _eye_L; }
Adafruit_ST7789 Eyes::eye_R() { return _eye_R; }
uint8_t Eyes::state() { return _state; }
void Eyes::state(uint8_t state) { _state = state; }

void Eyes::changeEyesExpression()
{
    switch (state())
    {
    case eyeState::NEUTRAL:
        NeutralBlinking();
        break;
    case eyeState::HAPPY:
        break;
    case eyeState::SAD:
        break;
    case eyeState::MAD:
        break;
    case eyeState::SCARED:
        break;
    case eyeState::SURPRISED:
        break;
    case eyeState::DISGUSTED:
        break;
    case eyeState::CRYING:
        break;
    case eyeState::VOID:
        break;
    default:
        Serial.printf("Not allowed state");
        break;
    }
}