#include "samples.h"

#include <SteamiMicrophone.h>

#include <cmath>
#include <cstdio>

// Le niveau sonore et la note dominante, deux fois par seconde. Le niveau est une estimation, sans
// étalonnage de la carte. Sous 60 dB, le bruit d'une pièce calme donnerait une note au hasard : la
// ligne s'arrête alors au niveau.

void microphoneNiveau(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    SteamiMicrophone microphone;
    if (!microphone.begin()) {
        printf("Pas de microphone : %s\r\n", microphone.error());
        return;
    }

    while (true) {
        steami.sleep(500);  // avant la mesure : au démarrage, le micro donne un niveau trop haut
        const float niveau = microphone.read();
        const float hertz  = niveau < 60 ? NAN : microphone.frequency();
        printf("Niveau : %.1f dB", niveau);
        if (!std::isnan(hertz)) printf("  Fréquence : %.0f Hz", hertz);
        printf("\r\n");
    }
}
