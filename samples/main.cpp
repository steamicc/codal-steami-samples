#include "samples.h"

// La seule liste des options : la CI construit chacune de celles qui sont citees ici.
#if defined(LEDS_BOUTONS_SAMPLE)
static constexpr auto sample = ledsBoutons;
#elif defined(CONSOLE_SAMPLE)
static constexpr auto sample = console;
#elif defined(I2C_INTERNE_SAMPLE)
static constexpr auto sample = i2cInterne;
#elif defined(SERIE_UN_FIL_SAMPLE)
static constexpr auto sample = serieUnFil;
#elif defined(BLE_ANNONCE_SAMPLE)
static constexpr auto sample = bleAnnonce;
#elif defined(JACDAC_MODULES_SAMPLE)
static constexpr auto sample = jacdacModules;
#elif defined(METEO_SAMPLE)
static constexpr auto sample = meteo;
#elif defined(DRIVER_BME280_SAMPLE)
static constexpr auto sample = driverBme280;
#elif defined(LUMIERE_COULEUR_SAMPLE)
static constexpr auto sample = lumiereCouleur;
#elif defined(DISTANCE_MESURE_SAMPLE)
static constexpr auto sample = distanceMesure;
#elif defined(BATTERIE_NIVEAU_SAMPLE)
static constexpr auto sample = batterieNiveau;
#elif defined(DRIVER_IMP34DT05_SAMPLE)
static constexpr auto sample = driverImp34dt05;
#elif defined(DRIVER_SSD1327_SAMPLE)
static constexpr auto sample = driverSsd1327;
#elif defined(DRIVER_DAPLINK_FLASH_SAMPLE)
static constexpr auto sample = driverDaplinkFlash;
#elif defined(HORLOGE_SAMPLE)
static constexpr auto sample = horloge;
#elif defined(FAUTE_SAMPLE)
static constexpr auto sample = faute;
#elif defined(COMPOSANTS_SAMPLE)
static constexpr auto sample = composants;
#elif defined(ACCUEIL_SAMPLE)
static constexpr auto sample = accueil;
#elif defined(FUS_WS_OPERATOR_SAMPLE)
static constexpr auto sample = FUS_WS_Operator;
#else  // CLIGNOTER_LED_SAMPLE
static constexpr auto sample = clignoterLed;
#endif

codal::STeaMi steami;

auto main() -> int
{
    steami.init();
    sample(steami);
    codal::release_fiber();
    return 0;
}
