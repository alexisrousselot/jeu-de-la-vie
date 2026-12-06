#include <iostream>
#include "console.h"
using namespace std;

// _____________________| AFFICHAGE CONSOLE |_____________________

void Console :: afficher(const Grille& grille, int delai)
    {
        cout << "\033[H\033[J"<< flush;
        for(int y=0; y<grille.getHauteur(); y++)
        {
            for(int x=0; x<grille.getLargeur(); x++)
            {
                if (grille.estVivante(x, y) == false) 
                {
                    cout << "\u2591\u2591" ;//affichage d'un carré vide
                }
                else 
                {
                    cout << "\u2588\u2588" ;//affichage d'un carré plein
                }
                
            }//fin for y
            cout << endl ;
        }//fin forx
        cout << endl ;
    }

// _____________________| EDITION (VIDE EN CONSOLE) |_____________________

void Console :: editer(Grille& grille) {}
