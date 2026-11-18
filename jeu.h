#pragma once 
#include "grille.h"
using namespace std;

class Jeu
{
    private:
    int delai;
    Grille grille;
    
    public:
    Jeu(int d, int l, int h);

    Jeu(int delai, int lignes, int colonnes,
    const vector<vector<int>>& matrice);

    void executer();
};