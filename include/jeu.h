#pragma once 
#include <utility>
#include <memory>
#include "grille.h"
#include "sauvegarde.h"
#include "afficheur.h"
using namespace std;

// _____________________| CLASSE JEU |_____________________

class Jeu
{
    private:
    int delai;
    int nb_iteration;
    Grille grille;
    Sauvegarde sauvegarde;
    unique_ptr<Afficheur> ptrAfficheur;
    
    public:
    Jeu(int d, int i, int l, int h);

    Jeu(int delai, int nb_iterations, int lignes, int colonnes,
    const vector<vector<int>>& matrice, unique_ptr<Afficheur>afficheur,
    const string& nomFichier);

    void executer();
};
