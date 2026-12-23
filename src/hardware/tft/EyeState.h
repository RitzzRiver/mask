#pragma once
#include <Arduino.h>
#include "hardware/tft/EyeState.h"

enum eyeState : uint8_t
{
    NEUTRAL,
    HAPPY,
    SAD,
    MAD,
    SCARED,
    SURPRISED,
    DISGUSTED,
    CRYING,
    VOID,
    COUNT
};

inline char *eyeStateName(int s)
{
    switch (s)
    {
    case 0:
        return "Neutral";
    case 1:
        return "Happy";
    case 2:
        return "Sad";
    case 3:
        return "Mad";
    case 4:
        return "Scared";
    case 5:
        return "Surprised";
    case 6:
        return "Disgusted";
    case 7:
        return "Crying";
    case 8:
        return "Void moment";
    default:
        return "Not allowed";
    }
}
