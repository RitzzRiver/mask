#pragma once
#include <Arduino.h>

constexpr const uint8_t TFT_DC = 9;
constexpr const uint8_t TFT_RST = 8;
constexpr const uint8_t TFT_CS_L = 10;
constexpr const uint8_t TFT_CS_R = 14;

constexpr const uint16_t SCREEN_SIZE_X = 240;
constexpr const uint16_t SCREEN_SIZE_Y = 320;

constexpr const char *DEVICE_NAME = "Controller";
constexpr const char *SERVICE_UUID = "685edb37-f8bd-40da-85cb-e94e1f80c06f";
constexpr const char *CHARACTERISTIC_EYES_UUID = "bfad0488-6bb7-434c-95e2-9892450b9cce";
