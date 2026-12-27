#pragma once

#include <algorithm>
#include <array>
#include <cmath>

// Le jeu : un vaisseau tourne autour de la Terre et tire sur les astéroïdes. Les longueurs sont en
// unités de l'écran de 128 points, depuis le centre ; les angles en degrés, 0 vers la droite.
class Jeu {
  public:
    static constexpr float TERRE     = 15;
    static constexpr float VAISSEAU  = TERRE + 5;  // distance du vaisseau au centre
    static constexpr float ASTEROIDE = 5;
    static constexpr float BORD      = 64;

    struct Objet {
        float angle    = 0;
        float distance = 0;
        bool actif     = false;

        float x() const { return distance * std::cos(angle * RADIANS); }
        float y() const { return distance * std::sin(angle * RADIANS); }
    };

    explicit Jeu(float angleAsteroide) { asteroide = {angleAsteroide, BORD, true}; }

    float angle() const { return cap; }
    unsigned score() const { return points; }
    bool perdu() const { return fini; }
    const Objet& cible() const { return asteroide; }
    const std::array<Objet, 3>& tirs() const { return balles; }

    // sens : -1, 0 ou 1.
    void tourner(int sens, float secondes) { cap = std::remainder(cap + sens * 180 * secondes, 360.0F); }

    // Sans effet quand les trois balles sont en vol.
    void tirer()
    {
        for (Objet& balle : balles) {
            if (balle.actif) continue;
            balle = {cap, VAISSEAU, true};
            return;
        }
    }

    // angleSuivant : d'où viendra le prochain astéroïde si celui-ci est touché.
    void avancer(float secondes, float angleSuivant)
    {
        if (fini) return;

        // Par petits pas : une balle rapide ne passe pas à travers l'astéroïde.
        for (float reste = secondes; reste > 0; reste -= PAS) {
            const float dt = std::min(reste, PAS);
            asteroide.distance -= 16 * dt;
            for (Objet& balle : balles) {
                if (!balle.actif) continue;
                balle.distance += 60 * dt;
                balle.actif = balle.distance < BORD;
                if (balle.actif && std::hypot(balle.x() - asteroide.x(), balle.y() - asteroide.y()) <= ASTEROIDE) {
                    points++;
                    balle.actif = false;
                    asteroide   = {angleSuivant, BORD, true};
                }
            }
            if (asteroide.distance <= TERRE) {
                fini = true;
                return;
            }
        }
    }

  private:
    static constexpr float RADIANS = 3.14159265F / 180;
    static constexpr float PAS     = 0.02F;

    float cap       = 0;
    unsigned points = 0;
    bool fini       = false;
    Objet asteroide;
    std::array<Objet, 3> balles = {};
};
