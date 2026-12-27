#pragma once

#include <algorithm>
#include <cstdio>
#include <string>

// Un nombre a virgule, arrondi, avec toujours le meme nombre de decimales : decimal(3.05, 2) donne « 3.05 ».
inline std::string decimal(float value, unsigned digits)
{
    char text[32];
    snprintf(text, sizeof(text), "%.*f", static_cast<int>(digits), static_cast<double>(value));
    return text;
}

// Un entier precede de zeros : padded(440, 5) donne « 00440 ».
inline std::string padded(unsigned value, unsigned width)
{
    std::string text = std::to_string(value);
    return std::string(width - std::min<size_t>(width, text.size()), '0') + text;
}
