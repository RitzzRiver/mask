#include "Eyes.h"
#include <Adafruit_ST7789.h>
#include <SPI.h>
#include "assets/eye_open.h"
#include "assets/eye_closed.h"

Eyes::Eyes(Adafruit_ST7789 &tftl, Adafruit_ST7789 &tftr) : _eye_L(tftl), _eye_R(tftr) {};

void Eyes::NormalBlinking(uint16_t blinkDelay)
{
    _eye_L.drawRGBBitmap(0, 0, (uint16_t *)eye_open, EYE_OPEN_W, EYE_OPEN_H);
    _eye_R.drawRGBBitmap(0, 0, (uint16_t *)eye_open, EYE_OPEN_W, EYE_OPEN_H);
    delay(blinkDelay);
    _eye_L.drawRGBBitmap(0, 0, (uint16_t *)eye_closed, EYE_CLOSED_W, EYE_CLOSED_H);
    _eye_R.drawRGBBitmap(0, 0, (uint16_t *)eye_closed, EYE_CLOSED_W, EYE_CLOSED_H);
    delay(blinkDelay);
};
