#pragma once
#include <Arduino.h>
#include <Adafruit_ST7789.h>
#include "config/Config.h"
/**
 * @brief Initializer of the hardware stuff like screens pins and screen config.
 */
class Hardware
{
private:
    uint16_t _screenSizeX = 240;
    uint16_t _screenSizeY = 320;
    Adafruit_ST7789 _tftl;
    Adafruit_ST7789 _tftr;

    void _resetTFT();

public:
    Hardware();

    /**
     * @brief initializes the screens pins
     * @param CS_L CS terminal of left screen.
     * @param TFT_CS_R CS terminal of right screen.
     * @param TFT_RST Reset pin of the screen.
     */
    void initScreenPins();

    /// @brief Initializes the screens to display the eyes with a rotation of 1
    /// @param tftl the screen of the left eye
    /// @param tftr the screen of the right eye.
    void initEyesScreens();

    Adafruit_ST7789 &tftl();
    Adafruit_ST7789 &tftr();
};