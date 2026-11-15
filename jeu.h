#pragma once 
#include "grille.h"

class Jeu
{
    private:
    int delai;
    Grille grille;

    public:
    Jeu(int d);
    void executer();
};