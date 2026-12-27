#include "samples.h"

#include <SteamiMicrophone.h>

#include <cmath>
#include <cstdio>

// Le niveau sonore et la note dominante, deux fois par seconde. Le niveau est une estimation, sans
// étalonnage de la carte. Un son trop faible n'a pas de note : la ligne s'arrête au niveau.

void microphoneNiveau(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    SteamiMicrophone microphone;
    if (!microphone.begin()) {
        printf("Pas de microphone : %s\r\n", microphone.error());
        return;
    }

    while (true) {
        printf("Niveau : %.1f dB", microphone.read());
        const float hertz = microphone.frequency();
        if (!std::isnan(hertz)) printf("  Fréquence : %.0f Hz", hertz);
        printf("\r\n");
        steami.sleep(500);
    }
}
