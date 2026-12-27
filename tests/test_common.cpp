// Ce que les exemples calculent sans la carte. Aucune bibliotheque : g++ et assert suffisent.
#undef NDEBUG
#include <cassert>
#include <cstdio>

#include "frequency.h"
#include "text.h"
#include "../samples/demo/accueil/bille.h"
#include "../samples/demo/accueil/jeu.h"

int main()
{
    // Les zeros apres la virgule comptent, et le signe d'un nombre entre -1 et 0 aussi.
    assert(decimal(3.05F, 2) == "3.05");
    assert(decimal(-0.5F, 2) == "-0.50");
    assert(decimal(1013.0F, 2) == "1013.00");
    assert(decimal(87.0F, 0) == "87");

    assert(padded(440, 5) == "00440");
    assert(padded(123456, 5) == "123456");

    Frequency frequency;
    assert(frequency.hertz() == 440 && frequency.rank() == 2);
    assert(frequency.up() && frequency.hertz() == 540);
    assert(frequency.down() && frequency.down() && frequency.hertz() == 340);
    for (int i = 0; i < 3; i++) assert(frequency.down());
    assert(frequency.hertz() == 40);
    assert(!frequency.down());

    // Jamais 0 Hz : la periode serait une division par zero.
    frequency.right();
    for (int i = 0; i < 3; i++) assert(frequency.down());
    assert(frequency.hertz() == 10);
    assert(!frequency.down() && frequency.hertz() == 10);

    // Le curseur reste sous les 5 chiffres affiches, et un chiffre s'arrete a 9.
    for (int i = 0; i < 9; i++) frequency.left();
    assert(frequency.rank() == 4);
    for (int i = 0; i < 9; i++) assert(frequency.up());
    assert(!frequency.up() && frequency.hertz() == 90010);
    for (int i = 0; i < 9; i++) frequency.right();
    assert(frequency.rank() == 0);

    // La bille roule du côté qui descend, et reste dans la boîte.
    Bille bille;
    bille.avancer(0.5F, 0, 0.05F);
    assert(bille.x > 64 && bille.y == 64);
    for (int i = 0; i < 1000; i++) {
        bille.avancer(1, 1, 0.25F);
        assert(bille.x >= Bille::BORD + Bille::RAYON && bille.x <= 128 - Bille::BORD - Bille::RAYON);
        assert(bille.y >= Bille::BORD + Bille::RAYON && bille.y <= 128 - Bille::BORD - Bille::RAYON);
    }
    assert(bille.x > 64 && bille.y < 64);

    // Un tir dans l'axe touche l'astéroïde, même quand l'écran est lent.
    for (const float image : {0.01F, 0.1F, 0.25F}) {
        Jeu jeu(0);
        jeu.tirer();
        for (float t = 0; t < 1; t += image) jeu.avancer(image, 90);
        assert(jeu.score() == 1 && !jeu.perdu() && jeu.cible().angle == 90);
    }

    // Trois balles en vol au plus, et un tir de l'autre côté ne touche rien.
    Jeu rate(180);
    for (int i = 0; i < 5; i++) rate.tirer();
    for (int i = 0; i < 20; i++) rate.avancer(0.05F, 0);
    assert(rate.score() == 0);
    for (const auto& balle : rate.tirs()) assert(!balle.actif);

    // Sans tir, la Terre est perdue en trois secondes environ, et le jeu s'arrête.
    float duree = 0;
    for (; !rate.perdu(); duree += 0.05F) rate.avancer(0.05F, 0);
    assert(duree > 1.5F && duree < 3);

    // Un tour complet ramène le vaisseau au départ.
    Jeu tour(0);
    for (int i = 0; i < 20; i++) tour.tourner(1, 0.1F);
    assert(std::fabs(tour.angle()) < 0.1F);

    puts("OK");
}
