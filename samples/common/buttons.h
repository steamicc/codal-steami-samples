#pragma once

#include "CodalFiber.h"
#include "STM32Pin.h"

// Les entrees du MCP23009E : les quatre pads de la tete, puis la croix directionnelle.
constexpr uint8_t MCP_GPIO_1    = 0;
constexpr uint8_t MCP_GPIO_2    = 1;
constexpr uint8_t MCP_GPIO_3    = 2;
constexpr uint8_t MCP_GPIO_4    = 3;
constexpr uint8_t MCP_GP_RIGHT  = 4;
constexpr uint8_t MCP_GP_BOTTOM = 5;
constexpr uint8_t MCP_GP_LEFT   = 6;
constexpr uint8_t MCP_GP_UP     = 7;

// Vrai si le bouton est appuye, une fois qu'il est relache.
inline bool click_button(codal::STM32Pin* btn)
{
    if (btn->getDigitalValue() != 0) return false;

    while (btn->getDigitalValue() == 0) codal::fiber_sleep(1);
    return true;
}
