#include "grille.h"
#include "fichier.h"
#include "jeu.h"
#include "afficheur_console.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <utility>

using namespace std;

Jeu::Jeu(int d, int l, int h)
    : delai(d), grille(l, h), afficheur(make_unique<AfficheurConsole>())
{
    grille.motif();
}

Jeu::Jeu(const string& nomFichier, int d, unique_ptr<Afficheur> afficheur)
    : delai(d), grille(10, 10, {}), afficheur(move(afficheur))
{
    // on cree un pointeur qui pointe sur qfficheur console pqr default si aucun n est passe dans afficheur(move(afficheur)
    if (!this->afficheur) // verifie que le pointer est nul et que donc aucun afficheur fourni au constructeur
    {
        this->afficheur = make_unique<AfficheurConsole>(); // cree un pointeur afficheur console
    }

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
    afficheur->editerPattern(grille);

    int iteration=0;   
    while(1)
        {
        
            grille.evolution();
            afficheur->afficher(grille, iteration);
            this_thread::sleep_for(chrono::milliseconds(delai));
            iteration++;
        }
    }