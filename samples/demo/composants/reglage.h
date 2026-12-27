#pragma once

#include <algorithm>

// Le réglage de l'horloge : cinq champs, que la croix choisit et change. Le jour de la semaine se calcule.
class Reglage {
  public:
    enum Champ { JOUR, MOIS, ANNEE, HEURE, MINUTE, CHAMPS };

    Reglage(int jour, int mois, int annee, int heure, int minute) : valeurs{jour, mois, annee, heure, minute}
    {
        // Une horloge jamais réglée peut donner un jour ou un mois nul.
        for (int champ = 0; champ < CHAMPS; champ++) {
            valeurs[champ] = std::clamp(valeurs[champ], premier(champ), dernier(champ));
        }
        limiterJour();
    }

    int operator[](int champ) const { return valeurs[champ]; }

    // sens : 1 ou -1. Après la dernière valeur vient la première.
    void changer(int champ, int sens)
    {
        const int nombre = dernier(champ) - premier(champ) + 1;
        valeurs[champ]   = premier(champ) + (valeurs[champ] - premier(champ) + sens + nombre) % nombre;
        limiterJour();
    }

    // De 1, lundi, à 7, dimanche, pour les années 2000 à 2099.
    int jourDeSemaine() const
    {
        static constexpr int DECALAGE[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
        const int annee                 = 2000 + valeurs[ANNEE] - (valeurs[MOIS] < 3 ? 1 : 0);
        const int depuisDimanche =
            (annee + annee / 4 - annee / 100 + annee / 400 + DECALAGE[valeurs[MOIS] - 1] + valeurs[JOUR]) % 7;
        return depuisDimanche == 0 ? 7 : depuisDimanche;
    }

  private:
    int valeurs[CHAMPS];

    static int premier(int champ) { return champ == JOUR || champ == MOIS ? 1 : 0; }

    int dernier(int champ) const
    {
        static constexpr int DERNIERS[CHAMPS] = {31, 12, 99, 23, 59};
        return champ == JOUR ? joursDuMois() : DERNIERS[champ];
    }

    int joursDuMois() const
    {
        const int mois = std::clamp(valeurs[MOIS], 1, 12);
        if (mois == 2) return valeurs[ANNEE] % 4 == 0 ? 29 : 28;
        return mois == 4 || mois == 6 || mois == 9 || mois == 11 ? 30 : 31;
    }

    void limiterJour() { valeurs[JOUR] = std::min(valeurs[JOUR], joursDuMois()); }
};
