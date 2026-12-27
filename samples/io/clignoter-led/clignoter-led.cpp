#include "samples.h"

#include <SteamiLed.h>

// La LED passe au rouge, au vert, puis au bleu.

void clignoterLed(codal::STeaMi& steami)
{
    SteamiLed led;

    while (true) {
        for (const auto couleur : {SteamiLed::RED, SteamiLed::GREEN, SteamiLed::BLUE}) {
            led.on(couleur);
            steami.sleep(500);
            led.off(couleur);
        }
    }
}
