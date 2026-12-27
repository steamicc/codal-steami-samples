#include "samples.h"

#include <STM32RTC.h>
#include <SteamiAccelerometer.h>
#include <SteamiBattery.h>
#include <SteamiBoard.h>
#include <SteamiColor.h>
#include <SteamiDistance.h>
#include <SteamiGyroscope.h>
#include <SteamiIMP34DT05.h>
#include <SteamiLight.h>
#include <SteamiMagnetometer.h>
#include <SteamiUsbFile.h>

#include <cmath>
#include <cstdio>
#include <iterator>
#include <string>

#include "connecteurs.h"
#include "demo.h"
#include "programmes.h"
#include "reglage.h"
#include "text.h"

// Essaie la carte composant par composant. Haut et bas choisissent dans la liste, A lance, MENU revient.
// Le même programme sur toutes les STeaMi : ce qu'une carte n'a pas, l'écran le dit.

namespace {

// Dit pourquoi un programme ne peut rien montrer, puis attend MENU.
void absent(Demo& demo, const char* titre, const char* raison)
{
    printf("%s : %s\r\n", titre, raison);
    demo.ecran.clear();
    demo.ecran.title(titre);
    demo.ecran.text("Absent");
    demo.ecran.subtitle("MENU : retour");
    demo.ecran.show();
    while (!demo.suivant()) demo.steami.sleep(20);
}

void mesurerDistance(Demo& demo)
{
    SteamiDistance distance;
    if (!distance.begin()) return absent(demo, "Distance", distance.error());

    while (!demo.suivant()) {
        const int mm = distance.read();
        demo.ecran.clear();
        demo.ecran.title("Distance");
        if (mm < 0) demo.ecran.value("--", "mm");
        else demo.ecran.value(mm, "mm");
        demo.ecran.bar(mm < 0 ? NAN : static_cast<float>(mm), 2000, 12);
        demo.ecran.show();
        demo.steami.sleep(20);
    }
}

// Gauche et droite passent de l'accélération à la rotation, puis au champ magnétique.
void mesurerMouvement(Demo& demo)
{
    SteamiAccelerometer accelerometre;
    SteamiGyroscope gyroscope;
    SteamiMagnetometer magnetometre;
    int choix = 0;

    while (!demo.suivant()) {
        if (demo.boutons.wasPressed(SteamiButton::RIGHT)) choix = (choix + 1) % 3;
        if (demo.boutons.wasPressed(SteamiButton::LEFT)) choix = (choix + 2) % 3;

        static constexpr const char* TITRES[] = {"Accel. (g)", "Gyro (deg/s)", "Aimant (uT)"};
        const SteamiVector v = choix == 0 ? accelerometre.read() : choix == 1 ? gyroscope.read() : magnetometre.read();
        const std::string lignes[] = {"x " + decimal(v.x, 2), "y " + decimal(v.y, 2), "z " + decimal(v.z, 2)};
        demo.ecran.clear();
        demo.ecran.title(TITRES[choix]);
        for (int i = 0; i < 3; i++) demo.ecran.text(lignes[i].c_str(), demo.taille(36), demo.taille(42 + 16 * i));
        demo.ecran.subtitle("< autre >");
        demo.ecran.show();
        demo.steami.sleep(20);
    }
}

void mesurerLumiere(Demo& demo)
{
    SteamiLight lumiere;
    SteamiColor couleur;
    if (!lumiere.begin()) return absent(demo, "Lumière", lumiere.error());

    while (!demo.suivant()) {
        const std::string niveau = std::to_string(lumiere.read());
        demo.ecran.clear();
        demo.ecran.title("Lumière");
        demo.ecran.circle(demo.ecran.centerX(), demo.ecran.centerY(), demo.taille(24), couleur.rgb(), true);
        demo.ecran.circle(demo.ecran.centerX(), demo.ecran.centerY(), demo.taille(24), STEAMI_GRAY);
        demo.ecran.subtitle(niveau.c_str());
        demo.ecran.show();
        demo.steami.sleep(20);
    }
}

void ecouter(Demo& demo)
{
    static SteamiIMP34DT05 micro;  // son interruption l'utilise : hors de la pile
    if (!micro.begin()) return absent(demo, "Micro", "le micro ne démarre pas");

    while (!demo.suivant()) {
        const float niveau    = micro.levelDbSpl();
        const float frequence = micro.dominantFrequencyHz();
        demo.ecran.clear();
        demo.ecran.gauge(niveau, 30, 110);
        demo.ecran.value(niveau, "dB", SteamiAt::CENTER, "SON");
        demo.ecran.subtitle((std::isnan(frequence) ? std::string("-- Hz") : decimal(frequence, 0) + " Hz").c_str());
        demo.ecran.show();
        demo.steami.sleep(20);
    }
    micro.end();
}

// Haut et bas choisissent un champ, gauche et droite le changent. A enregistre, B annule.
void reglerHorloge(Demo& demo, codal::STM32RTC& horloge)
{
    static constexpr const char* NOMS[] = {"Jour", "Mois", "An", "Heure", "Minute"};
    const auto heure = horloge.getTime();  // avant la date : c'est elle qui la fige
    const auto date  = horloge.getDate();
    Reglage reglage(date.day, static_cast<int>(date.month), date.year, heure.hours, heure.minutes);
    int champ = 0;

    while (!demo.boutons.wasPressed(SteamiButton::B) && !demo.boutons.isPressed(SteamiButton::MENU)) {
        if (demo.boutons.wasPressed(SteamiButton::A)) {
            const bool regle =
                horloge.setTime(reglage[Reglage::HEURE], reglage[Reglage::MINUTE], 0) &&
                horloge.setDate(static_cast<RTC_Week_Day>(reglage.jourDeSemaine()), reglage[Reglage::JOUR],
                                static_cast<RTC_Month>(reglage[Reglage::MOIS]), reglage[Reglage::ANNEE]);
            printf("Horloge %s\r\n", regle ? "réglée" : "non réglée");
            return;
        }
        if (demo.boutons.wasPressed(SteamiButton::UP)) champ--;
        if (demo.boutons.wasPressed(SteamiButton::DOWN)) champ++;
        champ = (champ + Reglage::CHAMPS) % Reglage::CHAMPS;
        if (demo.boutons.wasPressed(SteamiButton::LEFT)) reglage.changer(champ, -1);
        if (demo.boutons.wasPressed(SteamiButton::RIGHT)) reglage.changer(champ, 1);

        std::string lignes[Reglage::CHAMPS];
        const char* textes[Reglage::CHAMPS];
        for (int i = 0; i < Reglage::CHAMPS; i++) {
            lignes[i] = std::string(NOMS[i]) + " " + padded(reglage[i], 2);
            textes[i] = lignes[i].c_str();
        }
        demo.ecran.clear();
        demo.ecran.menu(textes, champ);
        demo.ecran.show();
        demo.steami.sleep(5);
    }
}

void lireHeure(Demo& demo)
{
    static constexpr const char* JOURS[] = {"?", "lun.", "mar.", "mer.", "jeu.", "ven.", "sam.", "dim."};
    static codal::STM32RTC horloge;
    static const bool prete = horloge.init();
    if (!prete) return absent(demo, "Horloge", "elle ne démarre pas");

    while (!demo.suivant()) {
        if (demo.boutons.wasPressed(SteamiButton::A)) {
            demo.oublierAppuis();
            reglerHorloge(demo, horloge);
            continue;
        }
        const auto heure = horloge.getTime();
        const auto date  = horloge.getDate();
        const std::string maintenant =
            padded(heure.hours, 2) + ":" + padded(heure.minutes, 2) + ":" + padded(heure.seconds, 2);
        const std::string jour = padded(date.day, 2) + "/" + padded(static_cast<unsigned>(date.month), 2) + "/" +
                                 padded(date.year, 2);
        demo.ecran.clear();
        demo.ecran.title(JOURS[static_cast<unsigned>(date.weekday) % 8]);
        demo.ecran.value(maintenant.c_str(), jour.c_str());
        demo.ecran.subtitle("A : régler");
        demo.ecran.show();
        demo.attendre(100);
    }
}

// Un disque par bouton, plein pendant l'appui. MENU, lui, revient à la liste.
void montrerBoutons(Demo& demo)
{
    static constexpr struct {
        SteamiButton bouton;
        const char* nom;
        int x, y;
    } BOUTONS[] = {{SteamiButton::UP, "", 40, 44},    {SteamiButton::DOWN, "", 40, 84},
                   {SteamiButton::LEFT, "", 20, 64},  {SteamiButton::RIGHT, "", 60, 64},
                   {SteamiButton::A, "A", 88, 76},    {SteamiButton::B, "B", 106, 54}};

    while (!demo.suivant()) {
        demo.ecran.clear();
        demo.ecran.title("Boutons");
        for (const auto& b : BOUTONS) {
            const bool appuye = demo.boutons.isPressed(b.bouton);
            const int16_t x = demo.taille(b.x), y = demo.taille(b.y);
            demo.ecran.circle(x, y, demo.taille(9), STEAMI_YELLOW, appuye);
            demo.ecran.text(b.nom, x - demo.ecran.textWidth(b.nom) / 2, y - demo.ecran.textHeight() / 2,
                            appuye ? STEAMI_BLACK : STEAMI_WHITE);
        }
        demo.ecran.subtitle("MENU : retour");
        demo.ecran.show();
        demo.steami.sleep(5);
    }
}

// Des formes qui grandissent, de couleur en couleur.
void dessiner(Demo& demo)
{
    static constexpr SteamiRgb COULEURS[] = {STEAMI_WHITE, STEAMI_RED, STEAMI_GREEN, STEAMI_BLUE, STEAMI_YELLOW};
    constexpr int TAILLE_MAX              = 60;
    int forme = 0, couleur = 0, rayon = 0;
    const int16_t cx = demo.ecran.centerX(), cy = demo.ecran.centerY();

    while (!demo.suivant()) {
        const SteamiRgb c = COULEURS[couleur];
        const int16_t r   = demo.taille(static_cast<float>(rayon));
        if (rayon == 0) demo.ecran.clear();
        switch (forme) {
            case 0: demo.ecran.circle(cx, cy, r, c, true); break;
            case 1: demo.ecran.rect(cx - r * 7 / 10, cy - r * 7 / 10, r * 14 / 10, r * 14 / 10, c, true); break;
            case 2:
                demo.ecran.triangle(cx, cy - r, cx - r * 87 / 100, cy + r / 2, cx + r * 87 / 100, cy + r / 2, c, true);
                break;
            case 3: demo.ecran.circle(cx, cy, r, c); break;
            default:
                demo.ecran.line(cx, cy - demo.taille(TAILLE_MAX), cx + r, cy, c);
                demo.ecran.line(cx, cy + demo.taille(TAILLE_MAX), cx - r, cy, c);
        }
        demo.ecran.show();
        rayon += 4;
        if (rayon > TAILLE_MAX) {
            rayon   = 0;
            forme   = (forme + 1) % 5;
            couleur = (couleur + 1) % static_cast<int>(std::size(COULEURS));
            demo.attendre(300);
        }
        demo.steami.sleep(5);
    }
}

// Trois pages, que A fait défiler.
void mesurerBatterie(Demo& demo)
{
    SteamiBattery batterie;
    if (!batterie.begin()) return absent(demo, "Batterie", batterie.error());
    int page = 0;

    while (!demo.suivant()) {
        if (demo.boutons.wasPressed(SteamiButton::A)) page = (page + 1) % 3;

        demo.ecran.clear();
        demo.ecran.title("Batterie");
        demo.ecran.subtitle("A : suite");
        if (page == 0) {
            demo.ecran.value(static_cast<int>(batterie.percent()), "%", SteamiAt::CENTER,
                             batterie.isCharging() ? "EN CHARGE" : nullptr);
        }
        else if (page == 1) {
            demo.ecran.value(batterie.voltage(), "V", SteamiAt::W);
            demo.ecran.value(static_cast<int>(batterie.current()), "mA", SteamiAt::E);
        }
        else {
            demo.ecran.value(static_cast<int>(batterie.capacity()), "mAh", SteamiAt::W);
            demo.ecran.value(batterie.temperature(), "C", SteamiAt::E);
        }
        demo.ecran.show();
        for (int i = 0; i < 25 && !demo.boutons.isPressed(SteamiButton::MENU) &&
                        !demo.boutons.isPressed(SteamiButton::A);
             i++) {
            demo.steami.sleep(20);
        }
    }
}

// Écrit la distance chaque seconde dans DEMO.CSV, sur le disque USB. Le fichier d'avant est effacé : il
// faut donc appuyer sur A. Débrancher puis rebrancher la carte montre le nouveau.
void enregistrer(Demo& demo)
{
    demo.ecran.clear();
    demo.ecran.title("Fichier USB");
    demo.ecran.text("A : commencer");
    demo.ecran.subtitle("efface le", "fichier");
    demo.ecran.show();
    while (!demo.boutons.wasPressed(SteamiButton::A)) {
        if (demo.suivant()) return;
        demo.steami.sleep(5);
    }
    demo.ecran.clear();
    demo.ecran.title("Fichier USB");
    demo.ecran.text("Effacement...");
    demo.ecran.show();

    SteamiUsbFile fichier;
    SteamiDistance distance;
    if (!fichier.setName("DEMO", "CSV") || !fichier.clear() || !fichier.writeLine("temps_s;distance_mm")) {
        return absent(demo, "Fichier USB", fichier.error());
    }

    const auto debut = codal::system_timer_current_time();
    int mesures      = 0;
    while (!demo.suivant()) {
        const auto secondes = static_cast<unsigned>((codal::system_timer_current_time() - debut) / 1000);
        const std::string ligne = std::to_string(secondes) + ";" + std::to_string(distance.read());
        const bool ecrite       = fichier.writeLine(ligne.c_str());
        if (ecrite) mesures++;
        printf("%s%s\r\n", ligne.c_str(), ecrite ? "" : " (non enregistrée)");

        demo.ecran.clear();
        demo.ecran.title("DEMO.CSV");
        demo.ecran.value(mesures, mesures > 1 ? "mesures" : "mesure");
        demo.ecran.subtitle("Rebrancher", "pour le lire");
        demo.ecran.show();
        demo.attendre(1'000);
    }
}

constexpr Programme PROGRAMMES[] = {{"Air", mesurerAir},
                                    {"Distance", mesurerDistance},
                                    {"Mouvement", mesurerMouvement},
                                    {"Lumière", mesurerLumiere},
                                    {"Micro", ecouter},
                                    {"Horloge", lireHeure},
                                    {"Son", sonner},
                                    {"Boutons", montrerBoutons},
                                    {"LED", eclairer},
                                    {"Écran", dessiner},
                                    {"Batterie", mesurerBatterie},
                                    {"Pads", essayerPads},
                                    {"Broches", essayerBroches},
                                    {"PWM", essayerPwm},
                                    {"Analogique", essayerAnalogique},
                                    {"Jacdac", essayerJacdac},
                                    {"Fichier USB", enregistrer},
                                    {"Qwiic", essayerQwiic}};

}  // namespace

void composants(codal::STeaMi& steami)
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

    constexpr int NOMBRE = std::size(PROGRAMMES);
    const char* noms[NOMBRE];
    for (int i = 0; i < NOMBRE; i++) noms[i] = PROGRAMMES[i].nom;

    printf("%s : %d programmes\r\n", Steami.releaseName(), NOMBRE);
    int choix = 0;
    while (true) {
        ecran.clear();
        choix = ecran.menu(noms, choix);
        ecran.show();

        int pas = 0;
        while (pas == 0 && !boutons.wasPressed(SteamiButton::A)) {
            pas = boutons.wasPressed(SteamiButton::DOWN) - boutons.wasPressed(SteamiButton::UP);
            steami.sleep(5);
        }
        if (pas != 0) {
            choix += pas;
            continue;
        }
        printf("Programme : %s\r\n", PROGRAMMES[choix].nom);
        demo.oublierAppuis();
        PROGRAMMES[choix].lancer(demo);
        demo.oublierAppuis();
    }
}
