#include "samples.h"

#include <SteamiAccelerometer.h>
#include <SteamiBoard.h>
#include <SteamiButtons.h>
#include <SteamiCompass.h>
#include <SteamiHumidity.h>
#include <SteamiLed.h>
#include <SteamiPressure.h>
#include <SteamiScreen.h>
#include <SteamiTemperature.h>

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "bille.h"
#include "frequency.h"
#include "jeu.h"
#include "text.h"

// La démonstration de la carte : six programmes, et le bouton MENU passe de l'un à l'autre. La même sur
// toutes les STeaMi : chaque grandeur vient du capteur de la carte, et les dessins suivent la taille de l'écran.

namespace {

struct Demo {
    codal::STeaMi& steami;
    SteamiScreen& ecran;
    SteamiButtons& boutons;

    // Vrai quand il faut passer au programme suivant.
    bool suivant() { return boutons.wasPressed(SteamiButton::MENU); }

    // Une longueur de l'écran de 128 points, sur celui de la carte.
    int16_t taille(float unites) { return static_cast<int16_t>(std::lround(unites * ecran.width() / 128)); }
};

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

void mesurer(Demo& demo)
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
        for (int i = 0; i < 25 && !demo.boutons.isPressed(SteamiButton::MENU); i++) demo.steami.sleep(20);
    }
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

    static constexpr struct {
        const char* nom;
        void (*lancer)(Demo&);
    } PROGRAMMES[] = {{"jeu", jouer},      {"son", sonner},         {"mesures", mesurer},
                      {"LED", eclairer},   {"boussole", orienter},  {"bille", pencher}};
    while (true) {
        for (const auto& programme : PROGRAMMES) {
            printf("Programme : %s\r\n", programme.nom);
            programme.lancer(demo);
        }
    }
}
