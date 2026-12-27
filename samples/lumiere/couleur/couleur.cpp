#include "samples.h"

#include <SteamiBoard.h>
#include <SteamiColor.h>
#include <SteamiLight.h>

#include <cstdio>

// La lumière et la couleur devant la carte, deux fois par seconde. Les V1a et V1b ont ce capteur, pas
// la V1c : l'exemple le dit et s'arrête.

void lumiereCouleur(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    SteamiLight lumiere;
    SteamiColor capteur;
    if (!lumiere.begin() || !capteur.begin()) {
        printf("Pas de capteur de lumière sur cette carte (%s)\r\n", Steami.releaseName());
        return;
    }

    while (true) {
        uint16_t rouge = 0, vert = 0, bleu = 0;
        printf("Lumière : %u", static_cast<unsigned>(lumiere.read()));
        if (capteur.read(rouge, vert, bleu)) {
            printf("  rouge=%u vert=%u bleu=%u", static_cast<unsigned>(rouge), static_cast<unsigned>(vert),
                   static_cast<unsigned>(bleu));
        }
        printf("\r\n");
        steami.sleep(500);
    }
}
