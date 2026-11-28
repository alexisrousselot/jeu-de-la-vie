#include "grille.h"
#include "jeu.h"
#include <iostream>
#include <thread>
#include <chrono>

using namespace std;

/*Jeu::Jeu(int d, int i, int l, int h)
    : delai(d), nb_iteration(i), grille(l, h)
{
    grille.motif();
}*/

Jeu::Jeu(int delai, int nb_iterations, int lignes, int colonnes, const vector<vector<int>>& matrice)
    : delai(delai), nb_iteration(nb_iterations), grille(colonnes, lignes, matrice)
{
}

void Jeu :: executer() //evolution de la grille et affichage de l'etat de la grille a chaque iteration

    {
    int iteration = 0;
       
    while(iteration < nb_iteration)
        {
            grille.evolution();
            grille.afficher();
            sauvegarde.sauvegarder(iteration, grille.getMatrice());
            cout<<endl; 
            cout  <<"ITERATION  = "<<iteration<<endl;
            this_thread::sleep_for(chrono::milliseconds(delai));
            iteration++;
        }
    }
