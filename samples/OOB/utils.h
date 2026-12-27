#pragma once

#include "buttons.h"
#include "text.h"

int wrap(int value, int min, int max)
{
    if (value < min)
        return max - (min - value);
    else if (value > max)
        return min + (value - max);
    else
        return value;
}

float clampf(float value, float min, float max)
{
    if (value < min)
        return min;
    else if (value > max)
        return max;
    else
        return value;
}
