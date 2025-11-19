#ifndef GRILLE_H
#define GRILLE_H

#include <vector>
using namespace std;

class Grille {
private:
    vector<vector<int>> plateau;
    int score;
    int taille;

public:
    Grille();
    void ajouterTuile();
    void afficher();
    bool deplacerGauche();
    bool deplacerDroite();
    bool deplacerHaut();
    bool deplacerBas();
    void transposer();
    void inverserLignes();
    bool aGagne();
    bool peutJouer();
    int getScore();
};

#endif