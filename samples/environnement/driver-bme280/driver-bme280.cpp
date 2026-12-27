#include "samples.h"

#include "BME280.h"

#include <cstdio>

// Le BME280 est le capteur de temperature, d'humidite et de pression de la STeaMi V1c
// (adresse I2C 0x76, soit 0xEC sur 8 bits). Les V1a et V1b ont a sa place un WSEN-HIDS et un
// WSEN-PADS : voir les exemples HTS221 et WSEN-PADS.

void driverBme280(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    printf("\r\n");
    printf("*******************************************\r\n");
    printf("*         Demonstration du BME280         *\r\n");
    printf("*******************************************\r\n");

    codal::BME280 bme(steami.i2cInt, 0xEC);

    while (!bme.init()) {
        printf("Pas de BME280 a l'adresse 0x76 (identifiant lu : %02X). Carte V1c ?\r\n", bme.whoAmI());
        steami.sleep(2'000);
    }

    printf("Identifiant : %02X\r\n", bme.whoAmI());

    bool state = false;

    while (true) {
        state = !state;
        steami.io.ledGreen.setDigitalValue(state ? 1 : 0);

        printf("Temperature : %.1f C\r\n", bme.getTemperature());
        printf("Humidite    : %.1f %%\r\n", bme.getHumidity());
        printf("Pression    : %.1f hPa\r\n", bme.getPressure());
        printf("\r\n");

        steami.sleep(1'000);
    }
}
