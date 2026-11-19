#include "grille.h"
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

Jeu::Jeu(int d, int lignes, int colonnes,
         const vector<vector<int>>& matrice)
    : delai(d), grille(colonnes, lignes, matrice)
{
}

void Jeu :: executer()
    {
    int iteration=0;   
    while(1)
        {
        
            grille.evolution();
            grille.afficher();
            cout<<endl; 
            cout  <<"ITERATION  = "<<iteration<<endl;
            this_thread::sleep_for(chrono::milliseconds(delai));
            iteration++;
        }
    }