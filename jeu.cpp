#include "grille.h"
#include "jeu.h"
#include <iostream>
#include <thread>
#include <chrono>

using namespace std;

Jeu::Jeu(int d){delai=d;}

void Jeu :: executer()
    {
    grille.motif();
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