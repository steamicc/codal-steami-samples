#pragma once

#include "demo.h"

// Les programmes que les deux démonstrations partagent.
void mesurerAir(Demo& demo);  // température, humidité et pression
void sonner(Demo& demo);      // un son, réglé chiffre par chiffre
void eclairer(Demo& demo);    // les trois couleurs de la LED
