#pragma once

#include <algorithm>

// Une bille qui roule dans une boîte carrée quand la carte penche. Les longueurs sont en unités de
// l'écran de 128 points ; le programme les met à la taille de son écran.
struct Bille {
    static constexpr float RAYON = 8;
    static constexpr float BORD  = 25;  // la boîte va de BORD à 128 - BORD : elle tient dans l'écran rond

    float x  = 64;
    float y  = 64;
    float vx = 0;  // en unités par seconde
    float vy = 0;

    // versDroite et versHaut : ce que mesure l'accéléromètre, en g. secondes : le temps passé.
    void avancer(float versDroite, float versHaut, float secondes)
    {
        vx = accelerer(vx, versDroite, secondes);
        vy = accelerer(vy, -versHaut, secondes);
        rebondir(x, vx, secondes);
        rebondir(y, vy, secondes);
    }

  private:
    static constexpr float GRAVITE     = 600;
    static constexpr float VITESSE_MAX = 200;

    static constexpr float PLAT        = 0.05F;  // en g : une table n'est jamais tout à fait plate
    static constexpr float FREINAGE    = 0.8F;   // part de la vitesse perdue en une seconde

    static float accelerer(float vitesse, float pente, float secondes)
    {
        if (pente > -PLAT && pente < PLAT) pente = 0;
        return std::clamp(vitesse * (1 - FREINAGE * secondes) + pente * GRAVITE * secondes, -VITESSE_MAX, VITESSE_MAX);
    }

    static void rebondir(float& position, float& vitesse, float secondes)
    {
        const float voulue = position + vitesse * secondes;
        position           = std::clamp(voulue, BORD + RAYON, 128 - BORD - RAYON);
        if (position != voulue) vitesse *= -0.6F;
    }
};
