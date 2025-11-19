#include "Grille.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

// Constructeur
Grille::Grille() {
    taille = 4;
    score = 0;
    plateau.resize(taille, vector<int>(taille, 0));
    srand(time(0));
    ajouterTuile();
    ajouterTuile();
}

// Ajoute une tuile (2 ou 4) dans une case vide aléatoire
void Grille::ajouterTuile() {
    vector<pair<int, int>> casesVides;

    for (int i = 0; i < taille; i++) {
        for (int j = 0; j < taille; j++) {
            if (plateau[i][j] == 0) {
                casesVides.push_back({ i, j });
            }
        }
    }

    if (!casesVides.empty()) {
        int index = rand() % casesVides.size();
        int valeur = (rand() % 10 < 9) ? 2 : 4;
        plateau[casesVides[index].first][casesVides[index].second] = valeur;
    }
}

// Affiche le plateau
void Grille::afficher() {
    cout << "\n=================================\n";
    cout << "         JEU 2048\n";
    cout << "=================================\n";
    cout << "Score: " << score << "\n\n";

    for (int i = 0; i < taille; i++) {
        cout << "+------+------+------+------+\n|";
        for (int j = 0; j < taille; j++) {
            if (plateau[i][j] == 0) {
                cout << setw(5) << " " << " |";
            }
            else {
                cout << setw(5) << plateau[i][j] << " |";
            }
        }
        cout << "\n";
    }
    cout << "+------+------+------+------+\n\n";
    cout << "Z=Haut  S=Bas  Q=Gauche  D=Droite  X=Quitter\n";
}

// Déplace les tuiles vers la gauche
bool Grille::deplacerGauche() {
    bool changement = false;

    for (int i = 0; i < taille; i++) {
        // Compresser : enlever les zéros
        vector<int> ligne;
        for (int j = 0; j < taille; j++) {
            if (plateau[i][j] != 0) {
                ligne.push_back(plateau[i][j]);
            }
        }

        // Fusionner les tuiles identiques adjacentes
        for (size_t j = 0; j < ligne.size(); j++) {
            if (j + 1 < ligne.size() && ligne[j] == ligne[j + 1]) {
                ligne[j] *= 2;
                score += ligne[j];
                ligne.erase(ligne.begin() + j + 1);
            }
        }

        // Remplir le reste avec des zéros
        while (ligne.size() < taille) {
            ligne.push_back(0);
        }

        // Vérifier si changement et mettre à jour le plateau
        for (int j = 0; j < taille; j++) {
            if (plateau[i][j] != ligne[j]) {
                changement = true;
            }
            plateau[i][j] = ligne[j];
        }
    }

    return changement;
}

// Déplace vers la droite
bool Grille::deplacerDroite() {
    inverserLignes();
    bool changement = deplacerGauche();
    inverserLignes();
    return changement;
}

// Déplace vers le haut
bool Grille::deplacerHaut() {
    transposer();
    bool changement = deplacerGauche();
    transposer();
    return changement;
}

// Déplace vers le bas
bool Grille::deplacerBas() {
    transposer();
    bool changement = deplacerDroite();
    transposer();
    return changement;
}

// Transpose la matrice
void Grille::transposer() {
    for (int i = 0; i < taille; i++) {
        for (int j = i + 1; j < taille; j++) {
            swap(plateau[i][j], plateau[j][i]);
        }
    }
}

// Inverse chaque ligne
void Grille::inverserLignes() {
    for (int i = 0; i < taille; i++) {
        for (int j = 0; j < taille / 2; j++) {
            swap(plateau[i][j], plateau[i][taille - 1 - j]);
        }
    }
}

// Vérifie si le joueur a gagné
bool Grille::aGagne() {
    for (int i = 0; i < taille; i++) {
        for (int j = 0; j < taille; j++) {
            if (plateau[i][j] == 2048) {
                return true;
            }
        }
    }
    return false;
}

// Vérifie s'il reste des mouvements possibles
bool Grille::peutJouer() {
    for (int i = 0; i < taille; i++) {
        for (int j = 0; j < taille; j++) {
            if (plateau[i][j] == 0) {
                return true;
            }
        }
    }

    for (int i = 0; i < taille; i++) {
        for (int j = 0; j < taille; j++) {
            if (j < taille - 1 && plateau[i][j] == plateau[i][j + 1]) {
                return true;
            }
            if (i < taille - 1 && plateau[i][j] == plateau[i + 1][j]) {
                return true;
            }
        }
    }

    return false;
}

int Grille::getScore() {
    return score;
}