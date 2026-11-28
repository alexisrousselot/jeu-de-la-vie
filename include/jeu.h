#pragma once 
#include "grille.h"
#include "sauvegarde.h"

using namespace std;

class Jeu
{
    private:
    int delai;
    int nb_iteration;
    Grille grille;
    Sauvegarde sauvegarde;
    
    public:
    Jeu(int d, int i, int l, int h);

    Jeu(int delai, int nb_iterations, int lignes, int colonnes,
    const vector<vector<int>>& matrice);

    void executer();
};