#pragma once

#include <STeaMi.h>
#include <SteamiButtons.h>
#include <SteamiScreen.h>

#include <cmath>
#include <cstdint>

// Ce que chaque programme d'une démonstration reçoit : la carte, son écran et ses boutons.
struct Demo {
    codal::STeaMi& steami;
    SteamiScreen& ecran;
    SteamiButtons& boutons;

    // Vrai quand il faut quitter le programme.
    bool suivant() { return boutons.wasPressed(SteamiButton::MENU); }

    // Oublie les appuis faits jusqu'ici : ils n'agissent pas sur le programme suivant.
    void oublierAppuis()
    {
        for (const auto bouton : {SteamiButton::A, SteamiButton::B, SteamiButton::MENU, SteamiButton::UP,
                                  SteamiButton::DOWN, SteamiButton::LEFT, SteamiButton::RIGHT}) {
            boutons.wasPressed(bouton);
        }
    }

    // Attend, sauf si MENU est appuyé : la sortie reste rapide.
    void attendre(int ms)
    {
        for (int t = 0; t < ms && !boutons.isPressed(SteamiButton::MENU); t += 20) steami.sleep(20);
    }

    // Une longueur de l'écran de 128 points, sur celui de la carte.
    int16_t taille(float unites) { return static_cast<int16_t>(std::lround(unites * ecran.width() / 128)); }
};

struct Programme {
    const char* nom;
    void (*lancer)(Demo&);
};
