#include "samples.h"

#include <SteamiButtons.h>
#include <SteamiLed.h>

#include <cstdio>

// Chaque appui sur A, B ou MENU allume ou éteint la LED rouge, verte ou bleue.

void ledsBoutons(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    static const struct {
        SteamiButton bouton;
        SteamiLed::Color couleur;
        const char* nom;
    } paires[] = {{SteamiButton::A, SteamiLed::RED, "A"},
                  {SteamiButton::B, SteamiLed::GREEN, "B"},
                  {SteamiButton::MENU, SteamiLed::BLUE, "MENU"}};

    // static : les interruptions des boutons lisent cet objet. Dans la pile, CODAL le déplacerait pendant
    // sleep(), et le programme planterait au prochain appui.
    static SteamiButtons boutons;
    SteamiLed led;
    boutons.begin();

    while (true) {
        for (const auto& paire : paires) {
            if (boutons.wasPressed(paire.bouton)) {  // une seule fois par appui
                led.toggle(paire.couleur);
                printf("Bouton %s\r\n", paire.nom);
            }
        }
        steami.sleep(5);
    }
}
