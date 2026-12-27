#pragma once

#include "STeaMi.h"

// Une fonction par exemple : samples/<theme>/<nom>/<nom>.cpp. main.cpp lance celui que choisit codal.json.

// io
void clignoterLed(codal::STeaMi& steami);
void ledsBoutons(codal::STeaMi& steami);

// communication
void console(codal::STeaMi& steami);
void i2cInterne(codal::STeaMi& steami);
void serieUnFil(codal::STeaMi& steami);
void bleAnnonce(codal::STeaMi& steami);
void jacdacModules(codal::STeaMi& steami);

// environnement
void meteo(codal::STeaMi& steami);
void driverBme280(codal::STeaMi& steami);
void driverWsen(codal::STeaMi& steami);

// lumiere
void driverApds9960(codal::STeaMi& steami);

// distance
void driverVl53l1x(codal::STeaMi& steami);

// batterie
void driverBq27441(codal::STeaMi& steami);

// microphone
void driverImp34dt05(codal::STeaMi& steami);

// ecran
void driverSsd1327(codal::STeaMi& steami);

// stockage
void driverDaplinkFlash(codal::STeaMi& steami);

// avance
void horloge(codal::STeaMi& steami);
void faute(codal::STeaMi& steami);

// demo
void composants(codal::STeaMi& steami);
void accueil(codal::STeaMi& steami);

// Un outil, et non un exemple : il change la pile radio de la carte.
void FUS_WS_Operator(codal::STeaMi& steami);
