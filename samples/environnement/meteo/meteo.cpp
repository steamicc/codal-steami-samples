#include "samples.h"

#include <SteamiBoard.h>
#include <SteamiHumidity.h>
#include <SteamiPressure.h>
#include <SteamiTemperature.h>

#include <cstdio>

// Le même programme sur toutes les STeaMi : chaque grandeur vient du capteur que la carte possède,
// le BME280 sur une V1c, le WSEN-HIDS et le WSEN-PADS sur une V1a ou une V1b.

void meteo(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    SteamiTemperature temperature;
    SteamiHumidity humidite;
    SteamiPressure pression;
    temperature.begin();
    humidite.begin();
    pression.begin();

    printf("Carte %s\r\n", Steami.releaseName());
    printf("Capteurs : température %s, humidité %s, pression %s\r\n", temperature.chip(), humidite.chip(),
           pression.chip());

    while (true) {
        printf("Température : %.2f °C  Humidité : %.2f %%  Pression : %.2f hPa  Altitude : %.2f m\r\n",
               temperature.read(), humidite.read(), pression.read(), pression.altitude());
        steami.sleep(1'000);
    }
}
