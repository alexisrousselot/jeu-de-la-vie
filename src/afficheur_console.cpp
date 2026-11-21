#include "afficheur_console.h"
#include <iostream>

using namespace std;

void AfficheurConsole::editerPattern(Grille&)
{
    // rien pas utilise ds le mode console
}

void AfficheurConsole::afficher(const Grille& grille, int iteration)
{
    cout << "\033[H\033[J" << flush;

    for (int y = 0; y < grille.getHauteur(); ++y)
    {
        for (int x = 0; x < grille.getLargeur(); ++x)
        {
            if (grille.estVivante(x, y))
            {
                cout << "\u2588\u2588";
                //cout <<'1';
            }
            else
            {
                cout << "\u2591\u2591";
                //cout <<'0';
            }
        }
        cout << endl;
    }

    cout << "ITERATION = " << iteration << endl;
}
