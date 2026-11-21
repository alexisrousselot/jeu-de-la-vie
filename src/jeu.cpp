#include "grille.h"
#include "fichier.h"
#include "jeu.h"
#include <iostream>
#include <thread>
#include <chrono>

using namespace std;

Jeu::Jeu(int d, int l, int h)
    : delai(d), grille(l, h)
{
    grille.motif();
}

Jeu::Jeu(const string& nomFichier, int d) 
    : grille(10,10,{}), delai(d) // valeur par defaut avant ecrasement
{
    int l=10,h=10;
    vector<vector<bool>> donnees;

    // Fichier fait le travail de lecture
    if (Fichier::chargerGrille(nomFichier,l,h,donnees)==true)
    {
        cout << "Largeur chargee = " << l << ", hauteur chargee = " << h << endl;

        if (l <= 0 || h <= 0)
        {
            cerr << "Erreur: Dimensions chargees invalides." << endl;
            return;
        }

        // On recree la grille base sur les valeurs lues du fichier
        grille = Grille(l,h,donnees);
    }

}


void Jeu :: executer()
    {
    afficheur.editerPattern(grille);

    int iteration=0;   
    while(1)
        {
        
            grille.evolution();
            afficheur.afficher(grille, iteration);
            cout<<endl; 
            cout  <<"ITERATION  = "<<iteration<<endl;
            this_thread::sleep_for(chrono::milliseconds(delai));
            iteration++;
        }
    }