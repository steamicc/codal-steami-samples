#include "samples.h"

#include <SteamiBoard.h>

#include <cstdio>

// Le BME280 est le capteur de température, d'humidité et de pression de la STeaMi V1c. Les V1a et
// V1b ont d'autres capteurs : l'exemple environnement/meteo marche sur toutes les cartes.
// Steami démarre le capteur et lui applique la calibration de la carte.

void driverBme280(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    SteamiBME280* bme = Steami.bme280();
    if (bme == nullptr) {
        printf("BME280 non détecté : cette carte est une %s\r\n", Steami.releaseName());
        return;
    }
    Steami.calibrate(SteamiChip::BME280);

    while (true) {
        const auto mesure = bme->read();  // les trois grandeurs d'une même mesure
        printf("Température : %.2f °C  Humidité : %.2f %%  Pression : %.2f hPa\r\n", mesure.temperature,
               mesure.humidity, mesure.pressure);
        steami.sleep(1'000);
    }
}
