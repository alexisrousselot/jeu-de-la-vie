#include "grille.h"
#include "jeu.h"
#include "afficheur.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <utility>

using namespace std;

// _____________________| CONSTRUCTEUR |_____________________

Jeu::Jeu(int delai, int nb_iterations, int lignes, int colonnes, const vector<vector<int>>& matrice,unique_ptr<Afficheur>afficheur,
         const string& nomFichier, bool torique)
    : delai(delai), nb_iteration(nb_iterations), grille(colonnes, lignes, matrice), sauvegarde(nomFichier), ptrAfficheur(move(afficheur))
{
    grille.setTorique(torique);
}

// _________________| BOUCLE PRINCIPALE DU JEU |______________

void Jeu :: executer() //evolution de la grille et affichage de l'etat de la grille a chaque iteration

    {
    int iteration = 0;
    ptrAfficheur->editer(grille);
       
    while(iteration < nb_iteration)
        {
            vector<vector<int>> avant = grille.getMatrice(); //etat de la grille avant l'evolution
            grille.evolution();
            vector<vector<int>> apres = grille.getMatrice(); //etat de la grille apres l'evolution

            ptrAfficheur->afficher(grille, iteration);
            sauvegarde.sauvegarder(iteration, apres);
            cout<<endl; 
            cout  <<"ITERATION  = "<<iteration<<endl;

            if (avant == apres) //la grille n'a pas change : l'automate n'evolue plus
            {
                cout << "La grille n'evolue plus : arret a l'iteration " << iteration << endl;
                break;
            }

            this_thread::sleep_for(chrono::milliseconds(delai));
            iteration++;
        }
    }
