#include "Jeu.h"
#include <iostream>
using namespace std;

Jeu::Jeu() : enCours(true) {}

void Jeu::jouer() {
    cout << "\n*** BIENVENUE DANS LE JEU 2048 ***\n";
    cout << "Combinez les tuiles pour atteindre 2048 !\n";

    while (enCours) {
        grille.afficher();

        if (grille.aGagne()) {
            cout << "\n*** FELICITATIONS ! Vous avez atteint 2048 ! ***\n";
            cout << "Score final: " << grille.getScore() << "\n";
            break;
        }

        if (!grille.peutJouer()) {
            cout << "\n*** GAME OVER ! Plus de mouvements possibles ***\n";
            cout << "Score final: " << grille.getScore() << "\n";
            break;
        }

        char commande;
        cout << "Votre choix: ";
        cin >> commande;

        bool mouvementValide = false;

        switch (commande) {
        case 'z':
        case 'Z':
            mouvementValide = grille.deplacerHaut();
            break;
        case 's':
        case 'S':
            mouvementValide = grille.deplacerBas();
            break;
        case 'q':
        case 'Q':
            mouvementValide = grille.deplacerGauche();
            break;
        case 'd':
        case 'D':
            mouvementValide = grille.deplacerDroite();
            break;
        case 'x':
        case 'X':
            enCours = false;
            cout << "\nMerci d'avoir joue !\n";
            return;
        default:
            cout << "\nCommande invalide ! Utilisez Z, S, Q, D ou X.\n";
            continue;
        }

        if (mouvementValide) {
            grille.ajouterTuile();
        }
        else {
            cout << "\nMouvement impossible dans cette direction !\n";
        }
    }

    cout << "\nVoulez-vous rejouer ? (O/N): ";
    char choix;
    cin >> choix;
    if (choix == 'O' || choix == 'o') {
        grille = Grille();
        enCours = true;
        jouer();
    }
}
