#include "samples.h"

#include <SteamiDistance.h>

#include <cstdio>

// La distance de l'objet placé devant la carte, deux fois par seconde.

void distanceMesure(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    SteamiDistance distance;
    if (!distance.begin()) {
        printf("Pas de mesure de distance : %s\r\n", distance.error());
        return;
    }

    while (true) {
        printf("Distance : %d mm\r\n", distance.read());
        steami.sleep(500);
    }
}
