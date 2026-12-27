#include "samples.h"

#include <SteamiBattery.h>

#include <cstdio>

// La charge, la tension et le courant de la batterie, toutes les deux secondes.

void batterieNiveau(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    SteamiBattery batterie;
    if (!batterie.begin()) {
        printf("Pas de batterie : %s\r\n", batterie.error());
        return;
    }

    while (true) {
        printf("Charge : %u %%  Tension : %.2f V  Courant : %d mA%s\r\n", static_cast<unsigned>(batterie.percent()),
               batterie.voltage(), static_cast<int>(batterie.current()), batterie.isCharging() ? " (en charge)" : "");
        steami.sleep(2'000);
    }
}
