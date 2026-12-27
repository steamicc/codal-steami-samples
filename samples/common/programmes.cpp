#include "programmes.h"

#include <SteamiHumidity.h>
#include <SteamiLed.h>
#include <SteamiPressure.h>
#include <SteamiTemperature.h>

#include <cmath>
#include <string>

#include "frequency.h"
#include "text.h"

void mesurerAir(Demo& demo)
{
    SteamiTemperature temperature;
    SteamiHumidity humidite;
    SteamiPressure pression;

    while (!demo.suivant()) {
        const float hpa = pression.read();
        demo.ecran.clear();
        demo.ecran.title("Air");
        demo.ecran.value(temperature.read(), "C", SteamiAt::W, "TEMP");
        demo.ecran.value(humidite.read(), "%", SteamiAt::E, "HUM");
        demo.ecran.subtitle((std::isnan(hpa) ? std::string("--") : decimal(hpa, 1) + " hPa").c_str());
        demo.ecran.show();
        demo.attendre(500);
    }
}

// Un son, dont la croix règle la fréquence chiffre par chiffre.
void sonner(Demo& demo)
{
    auto& hautParleur = demo.steami.io.speaker;
    Frequency frequence;
    bool change = true;

    while (!demo.suivant()) {
        if (demo.boutons.wasPressed(SteamiButton::LEFT)) frequence.left(), change = true;
        if (demo.boutons.wasPressed(SteamiButton::RIGHT)) frequence.right(), change = true;
        if (demo.boutons.wasPressed(SteamiButton::UP)) change |= frequence.up();
        if (demo.boutons.wasPressed(SteamiButton::DOWN)) change |= frequence.down();

        if (change) {
            change = false;
            hautParleur.setAnalogPeriodUs(1'000'000 / frequence.hertz());
            hautParleur.setAnalogValue(255);

            std::string curseur(Frequency::DIGITS, ' ');
            curseur[Frequency::DIGITS - 1 - frequence.rank()] = '^';
            const std::string nombre = padded(frequence.hertz(), Frequency::DIGITS);
            const int16_t x          = demo.ecran.centerX() - demo.ecran.textWidth(nombre.c_str(), 2) / 2;
            const int16_t y          = demo.ecran.centerY() - demo.ecran.textHeight(2) / 2;

            demo.ecran.clear();
            demo.ecran.title("Son (Hz)");
            demo.ecran.text(nombre.c_str(), x, y, STEAMI_WHITE, 2);
            demo.ecran.text(curseur.c_str(), x, y + demo.ecran.textHeight(2), STEAMI_LIGHT, 2);
            demo.ecran.subtitle("Croix : changer");
            demo.ecran.show();
        }
        demo.steami.sleep(5);
    }
    hautParleur.setAnalogValue(0);
}

// Haut et bas choisissent une couleur, A l'allume ou l'éteint.
void eclairer(Demo& demo)
{
    static const char* const COULEURS[] = {"Rouge", "Vert", "Bleu"};
    SteamiLed led;
    int choix = 0;

    while (!demo.suivant()) {
        if (demo.boutons.wasPressed(SteamiButton::UP)) choix--;
        if (demo.boutons.wasPressed(SteamiButton::DOWN)) choix++;
        demo.ecran.clear();
        choix = demo.ecran.menu(COULEURS, choix);
        demo.ecran.title("LED");
        demo.ecran.subtitle("A : changer");
        demo.ecran.show();
        if (demo.boutons.wasPressed(SteamiButton::A)) led.toggle(static_cast<SteamiLed::Color>(choix));
        demo.steami.sleep(5);
    }
    led.off();
}
