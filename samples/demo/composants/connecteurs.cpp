#include "connecteurs.h"

#include <STM32SingleWireSerial.h>
#include <SteamiPad.h>

#include <cstdio>
#include <iterator>
#include <string>

#include "text.h"

namespace {

struct Broche {
    const char* nom;
    codal::STM32Pin& pin;
};

// Rend une broche : une entrée ne force aucun niveau sur ce qui y est branché.
void liberer(codal::STM32Pin& broche) { broche.getDigitalValue(); }

}  // namespace

// Les quatre pads du haut de la carte. Un disque plein : le pad est relié à GND.
void essayerPads(Demo& demo)
{
    static constexpr const char* NOMS[] = {"24", "25", "28", "29"};
    SteamiPad pads[] = {SteamiPad(STEAMI_PAD_P24), SteamiPad(STEAMI_PAD_P25), SteamiPad(STEAMI_PAD_P28),
                        SteamiPad(STEAMI_PAD_P29)};
    for (auto& pad : pads) pad.setInput();

    while (!demo.suivant()) {
        demo.ecran.clear();
        demo.ecran.title("Pads P");
        for (int i = 0; i < 4; i++) {
            const int16_t x  = demo.taille(25 + 26 * i);
            const bool relie = pads[i].isAvailable() && pads[i].read() == 0;
            demo.ecran.circle(x, demo.taille(58), demo.taille(9), STEAMI_GREEN, relie);
            demo.ecran.text(NOMS[i], x - demo.ecran.textWidth(NOMS[i]) / 2, demo.taille(74));
        }
        demo.ecran.subtitle(pads[0].isAvailable() ? "Relier à GND" : "Sans réponse");
        demo.ecran.show();
        demo.steami.sleep(20);
    }
}

// Allume les broches du connecteur l'une après l'autre. A passe à l'auto-test : un fil relie P0 à la broche
// à essayer, et P0 doit en suivre le niveau ; haut et bas choisissent alors la broche.
// P5 et P11 manquent : ce sont les boutons A et B, dont l'appui relierait la sortie à la masse.
void essayerBroches(Demo& demo)
{
    auto& io         = demo.steami.io;
    Broche broches[] = {{"P0", io.p0},   {"P1", io.p1},   {"P2", io.p2},   {"P3", io.p3},   {"P4", io.p4},
                        {"P6", io.p6},   {"P7", io.p7},   {"P8", io.p8},   {"P9", io.p9},   {"P10", io.p10},
                        {"P12", io.p12}, {"P13", io.p13}, {"P14", io.p14}, {"P15", io.p15}, {"P16", io.p16},
                        {"P19", io.p19}, {"P20", io.p20}};
    constexpr int NOMBRE = std::size(broches);
    bool autotest        = false;
    int choix            = 0;

    while (!demo.suivant()) {
        const int avant = choix;
        if (demo.boutons.wasPressed(SteamiButton::A)) {
            autotest = !autotest;
            liberer(broches[choix].pin);
            io.p0.setPull(autotest ? codal::PullMode::Down : codal::PullMode::None);
        }
        // P0 écoute pendant l'auto-test : il ne s'essaie pas lui-même.
        const int premier = autotest ? 1 : 0;
        const int nombre  = NOMBRE - premier;
        int pas           = 1;
        if (autotest) {
            pas = demo.boutons.wasPressed(SteamiButton::DOWN) - demo.boutons.wasPressed(SteamiButton::UP);
        }
        choix = choix < premier ? premier : premier + (choix - premier + pas + nombre) % nombre;
        if (choix != avant) liberer(broches[avant].pin);

        Broche& broche = broches[choix];
        demo.ecran.clear();
        if (autotest) {
            broche.pin.setDigitalValue(1);
            demo.steami.sleep(2);
            const bool haut = io.p0.getDigitalValue() == 1;
            broche.pin.setDigitalValue(0);
            demo.steami.sleep(2);
            const bool bas = io.p0.getDigitalValue() == 0;
            demo.ecran.title("Fil vers P0");
            demo.ecran.value(broche.nom, haut && bas ? "relié" : "pas relié", haut && bas ? STEAMI_GREEN : STEAMI_RED);
            demo.ecran.subtitle("A : tour");
        }
        else {
            broche.pin.setDigitalValue(1);
            demo.ecran.title("Niveau haut");
            demo.ecran.value(broche.nom);
            demo.ecran.subtitle("A : auto-test");
        }
        demo.ecran.show();
        if (autotest) {
            demo.steami.sleep(20);
        }
        else {
            for (int i = 0; i < 25 && !demo.boutons.isPressed(SteamiButton::MENU) &&
                            !demo.boutons.isPressed(SteamiButton::A);
                 i++) {
                demo.steami.sleep(20);
            }
        }
    }
    io.p0.setPull(codal::PullMode::None);
    for (auto& broche : broches) liberer(broche.pin);
}

// Une LED branchée sur la broche s'éclaire peu à peu. Haut et bas changent de broche.
// P11 manque : c'est le bouton B.
void essayerPwm(Demo& demo)
{
    auto& io         = demo.steami.io;
    Broche broches[] = {{"P7", io.p7}, {"P10", io.p10}};
    int choix        = 0;
    int rapport      = 0;

    while (!demo.suivant()) {
        if (demo.boutons.wasPressed(SteamiButton::UP) || demo.boutons.wasPressed(SteamiButton::DOWN)) {
            broches[choix].pin.setAnalogValue(0);
            liberer(broches[choix].pin);
            choix   = 1 - choix;
            rapport = 0;
        }
        broches[choix].pin.setAnalogValue(rapport * 1023 / 100);
        demo.ecran.clear();
        demo.ecran.gauge(rapport);
        demo.ecran.value(rapport, "%", SteamiAt::CENTER, broches[choix].nom);
        demo.ecran.show();
        rapport = rapport >= 100 ? 0 : rapport + 2;
        demo.steami.sleep(20);
    }
    for (auto& broche : broches) {
        broche.pin.setAnalogValue(0);
        liberer(broche.pin);
    }
}

// La tension sur les trois grands pads, en pour cent de 3,3 V.
void essayerAnalogique(Demo& demo)
{
    auto& io         = demo.steami.io;
    Broche broches[] = {{"P0", io.p0}, {"P1", io.p1}, {"P2", io.p2}};

    while (!demo.suivant()) {
        const int16_t haut = demo.taille(60);
        demo.ecran.clear();
        demo.ecran.title("Analogique");
        for (int i = 0; i < 3; i++) {
            const int16_t x       = demo.taille(34 + 30 * i);
            const int16_t largeur = demo.taille(12);
            const int16_t rempli  = static_cast<int16_t>(broches[i].pin.getAnalogValue() * haut / 1023);
            demo.ecran.rect(x - largeur / 2, demo.taille(30), largeur, haut, STEAMI_GRAY);
            demo.ecran.rect(x - largeur / 2, demo.taille(30) + haut - rempli, largeur, rempli, STEAMI_GREEN, true);
            demo.ecran.text(broches[i].nom, x - demo.ecran.textWidth(broches[i].nom) / 2, demo.taille(94));
        }
        demo.ecran.show();
        demo.steami.sleep(20);
    }
    for (auto& broche : broches) liberer(broche.pin);
}

// Le fil du connecteur Jacdac, comme un port série : la carte envoie un nombre, ou montre celui qu'elle
// reçoit d'une autre carte. A change de sens.
void essayerJacdac(Demo& demo)
{
    static codal::STM32SingleWireSerial fil(demo.steami.io.jacdacTx);  // son interruption l'utilise : hors de la pile
    fil.init(115'200);
    fil.setMode(codal::SingleWireMode::SingleWireTx);
    bool envoi    = true;
    uint8_t envoye = 0;
    int recu      = -1;
    int tour      = 0;

    while (!demo.suivant()) {
        if (demo.boutons.wasPressed(SteamiButton::A)) {
            envoi = !envoi;
            fil.setMode(envoi ? codal::SingleWireMode::SingleWireTx : codal::SingleWireMode::SingleWireRx);
            recu = -1;
        }
        demo.ecran.clear();
        if (envoi) {
            if (++tour % 10 == 0) envoye++;
            fil.putc(static_cast<char>(envoye));
            demo.ecran.title("Jacdac envoie");
            demo.ecran.value(static_cast<int>(envoye));
            demo.ecran.subtitle("A : recevoir");
        }
        else {
            for (int octet = fil.getc(); octet != DEVICE_NO_DATA; octet = fil.getc()) recu = octet & 0xFF;
            demo.ecran.title("Jacdac reçoit");
            demo.ecran.value(recu < 0 ? "--" : std::to_string(recu).c_str());
            demo.ecran.subtitle("A : envoyer");
        }
        demo.ecran.show();
        demo.steami.sleep(50);
    }
    fil.setMode(codal::SingleWireMode::SingleWireDisconnected);
}

// Les adresses I2C qui répondent sur le connecteur Qwiic.
void essayerQwiic(Demo& demo)
{
    auto& bus = demo.steami.i2cExt;

    // Sans module, la première recherche dure une dizaine de secondes.
    demo.ecran.clear();
    demo.ecran.title("Qwiic");
    demo.ecran.text("Recherche...");
    demo.ecran.subtitle("MENU : retour");
    demo.ecran.show();

    while (!demo.suivant()) {
        int nombre = 0;
        std::string adresses[3];  // deux par ligne, pour l'écran de 128 points ; les suivantes sont seulement comptées
        for (uint8_t adresse = 0x08; adresse < 0x78 && !demo.boutons.isPressed(SteamiButton::MENU); adresse++) {
            if (bus.isDeviceAvailable(static_cast<uint8_t>(adresse << 1))) {
                char texte[8];
                snprintf(texte, sizeof(texte), "0x%02X ", static_cast<unsigned>(adresse));
                if (nombre < 6) adresses[nombre / 2] += texte;
                nombre++;
            }
            if (adresse % 8 == 0) demo.steami.sleep(1);
        }
        demo.ecran.clear();
        demo.ecran.title("Qwiic");
        demo.ecran.value(nombre, nombre > 1 ? "modules" : "module");
        demo.ecran.subtitle(adresses[0].c_str(), nombre > 2 ? adresses[1].c_str() : nullptr,
                            nombre > 4 ? adresses[2].c_str() : nullptr);
        demo.ecran.show();
        demo.attendre(500);
    }
}
