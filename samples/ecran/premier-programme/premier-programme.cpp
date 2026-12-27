#include "samples.h"

#include <SteamiScreen.h>

#include <cstdio>

// Un titre, une température fixe et un sous-titre, sur l'écran rond en couleur de la V1c comme sur
// l'écran gris des V1a et V1b.

void premierProgramme(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    static SteamiScreen ecran;
    if (!ecran.begin()) {  // en premier : l'image prend beaucoup de mémoire
        printf("Pas d'écran : %s\r\n", ecran.error());
        return;
    }

    ecran.clear();
    ecran.title("STeaMi");
    ecran.value(21.5F, "°C", SteamiAt::CENTER, "TEMP");
    ecran.subtitle("Bonjour !");
    ecran.show();  // envoie l'image à l'écran
}
