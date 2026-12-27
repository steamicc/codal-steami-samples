#pragma once

#include "STeaMi.h"
#include "mcp23009-e.h"
#include "ssd1327.h"

// Les ecrans communs aux exemples « Demo » et « OOB ». Chacun rend la main quand le bouton MENU est relache.

// Un son, dont la croix regle la frequence.
void buzzer_screen(codal::STeaMi& steami, codal::SSD1327& ssd, codal::MCP23009E& mcp);

// Les trois LED, choisies avec la croix et basculees avec le bouton A.
void rgb_screen(codal::STeaMi& steami, codal::SSD1327& ssd, codal::MCP23009E& mcp);
