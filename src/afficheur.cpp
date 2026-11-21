#include "afficheur.h"

#include <iostream>

using namespace std;

void Afficheur::afficher(const Grille& grille) const
{
    cout << "\033[H\033[J" << flush;

    for (int y = 0; y < grille.getHauteur(); ++y)
    {
        for (int x = 0; x < grille.getLargeur(); ++x)
        {
            if (grille.estVivante(x, y))
            {
                cout << "\u2588\u2588";
            }
            else
            {
                cout << "\u2591\u2591";
            }
        }
        cout << endl;
    }

    cout << endl;
}
