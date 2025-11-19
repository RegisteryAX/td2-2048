#ifndef JEU_H
#define JEU_H

#include "Grille.h"

class Jeu {
private:
    Grille grille;
    bool enCours;

public:
    Jeu();
    void jouer();
};

#endif