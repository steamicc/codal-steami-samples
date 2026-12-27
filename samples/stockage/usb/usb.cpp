#include "samples.h"

#include <SteamiTemperature.h>
#include <SteamiUsbFile.h>

#include <cstdio>

// Efface le fichier MESURES.CSV du disque USB, puis y ajoute la température toutes les deux secondes,
// et l'écrit sur la console.

void stockageUsb(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    SteamiUsbFile fichier;
    SteamiTemperature temperature;
    if (!fichier.setName("MESURES", "CSV") || !fichier.clear()) {
        printf("Pas de fichier : %s\r\n", fichier.error());
        return;
    }

    while (true) {
        char ligne[16];
        snprintf(ligne, sizeof(ligne), "%.2f", temperature.read());
        printf("%s%s\r\n", ligne, fichier.writeLine(ligne) ? "" : " (non enregistrée)");
        steami.sleep(2'000);
    }
}
