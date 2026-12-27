#include "samples.h"

#include <SteamiAccelerometer.h>
#include <SteamiBoard.h>
#include <SteamiCompass.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

#include "bille.h"
#include "demo.h"
#include "jeu.h"
#include "programmes.h"

// La démonstration de la carte : six programmes, et le bouton MENU passe de l'un à l'autre. La même sur
// toutes les STeaMi : chaque grandeur vient du capteur de la carte, et les dessins suivent la taille de l'écran.

namespace {

// Le temps passé entre deux images, en secondes. Un écran lent ne ralentit pas le mouvement.
class Chronometre {
  public:
    float secondes()
    {
        const auto maintenant = codal::system_timer_current_time();
        const auto ecoule     = static_cast<float>(maintenant - avant) / 1000;
        avant                 = maintenant;
        return std::min(ecoule, 0.25F);
    }

  private:
    CODAL_TIMESTAMP avant = codal::system_timer_current_time();
};

float angleAuHasard() { return static_cast<float>(codal::random(360)); }

void dessinerJeu(Demo& demo, const Jeu& jeu)
{
    SteamiScreen& ecran = demo.ecran;
    const int16_t cx    = ecran.centerX();
    const int16_t cy    = ecran.centerY();

    ecran.clear();
    ecran.title(std::to_string(jeu.score()).c_str());
    ecran.circle(cx, cy, demo.taille(Jeu::TERRE), STEAMI_BLUE, true);

    // Le vaisseau : un triangle dont la pointe regarde vers l'extérieur.
    int16_t x[3], y[3];
    for (int i = 0; i < 3; i++) {
        const float cap   = jeu.angle() * 3.14159265F / 180;
        const float coin  = cap + static_cast<float>(i) * 2.0943951F;
        x[i]              = cx + demo.taille(Jeu::VAISSEAU * std::cos(cap) + 5 * std::cos(coin));
        y[i]              = cy + demo.taille(Jeu::VAISSEAU * std::sin(cap) + 5 * std::sin(coin));
    }
    ecran.triangle(x[0], y[0], x[1], y[1], x[2], y[2], STEAMI_WHITE, true);

    for (const auto& balle : jeu.tirs()) {
        if (balle.actif) ecran.circle(cx + demo.taille(balle.x()), cy + demo.taille(balle.y()), demo.taille(1));
    }
    ecran.circle(cx + demo.taille(jeu.cible().x()), cy + demo.taille(jeu.cible().y()), demo.taille(Jeu::ASTEROIDE),
                 STEAMI_RED);
    ecran.show();
}

// Gauche et droite tournent le vaisseau, A tire, B recommence.
void jouer(Demo& demo)
{
    Jeu jeu(angleAuHasard());
    Chronometre chronometre;

    while (!demo.suivant()) {
        const float secondes = chronometre.secondes();
        if (jeu.perdu()) {
            demo.ecran.clear();
            demo.ecran.title("PERDU");
            demo.ecran.value(static_cast<int>(jeu.score()), "points");
            demo.ecran.subtitle("B : rejouer");
            demo.ecran.show();
            if (demo.boutons.wasPressed(SteamiButton::B)) jeu = Jeu(angleAuHasard());
        }
        else {
            jeu.tourner(demo.boutons.isPressed(SteamiButton::RIGHT) - demo.boutons.isPressed(SteamiButton::LEFT),
                        secondes);
            if (demo.boutons.wasPressed(SteamiButton::A)) jeu.tirer();
            jeu.avancer(secondes, angleAuHasard());
            dessinerJeu(demo, jeu);
        }
        demo.steami.sleep(5);
    }
}

// La rose des vents. Sans calibration enregistrée dans la carte, elle en demande une : A la commence.
void orienter(Demo& demo)
{
    SteamiCompass boussole;
    boussole.begin();

    static bool calibree = false;
    if (!calibree && boussole.isAvailable() && !Steami.calibrated(SteamiChip::LIS2MDL)) {
        demo.ecran.clear();
        demo.ecran.title("Calibration");
        demo.ecran.text("Appuyer sur A");
        demo.ecran.subtitle("puis tourner la", "carte 12 s");
        demo.ecran.show();
        while (!demo.boutons.wasPressed(SteamiButton::A)) {
            if (demo.suivant()) return;
            demo.steami.sleep(5);
        }
        demo.ecran.clear();
        demo.ecran.title("Calibration");
        demo.ecran.text("Tourner...");
        demo.ecran.show();
        calibree = boussole.calibrate(12);  // garde la mesure jusqu'à l'arrêt : n'écrit rien dans la carte
    }

    while (!demo.suivant()) {
        demo.ecran.clear();
        demo.ecran.compass(boussole.heading());
        demo.ecran.show();
        demo.steami.sleep(50);
    }
}

void pencher(Demo& demo)
{
    SteamiAccelerometer accelerometre;
    Bille bille;
    Chronometre chronometre;

    while (!demo.suivant()) {
        const auto g = accelerometre.read();
        // Sans capteur, la bille ne bouge pas.
        bille.avancer(std::isnan(g.y) ? 0 : g.y, std::isnan(g.x) ? 0 : g.x, chronometre.secondes());

        const int16_t bord = demo.taille(Bille::BORD);
        const int16_t cote = demo.ecran.width() - 2 * bord;
        demo.ecran.clear();
        demo.ecran.rect(bord, bord, cote, cote);
        demo.ecran.circle(demo.taille(bille.x), demo.taille(bille.y), demo.taille(Bille::RAYON), STEAMI_GREEN, true);
        demo.ecran.show();
        demo.steami.sleep(5);
    }
}

}  // namespace

void accueil(codal::STeaMi& steami)
{
    steami.serial.init(115'200);

    static SteamiScreen ecran;  // en premier : l'image prend beaucoup de mémoire
    if (!ecran.begin()) {
        printf("Pas d'écran : %s\r\n", ecran.error());
        return;
    }
    static SteamiButtons boutons;
    boutons.begin();
    Demo demo{steami, ecran, boutons};

    ecran.clear();
    ecran.title(Steami.releaseName());
    ecran.text("Bonjour !");
    ecran.subtitle("MENU : suite");
    ecran.show();
    while (!demo.suivant()) steami.sleep(5);
    codal::seed_random(static_cast<uint32_t>(codal::system_timer_current_time()));  // jamais le même jeu

    static constexpr Programme PROGRAMMES[] = {{"jeu", jouer},    {"son", sonner},        {"mesures", mesurerAir},
                                               {"LED", eclairer}, {"boussole", orienter}, {"bille", pencher}};
    while (true) {
        for (const auto& programme : PROGRAMMES) {
            printf("Programme : %s\r\n", programme.nom);
            demo.oublierAppuis();
            programme.lancer(demo);
        }
    }
}
