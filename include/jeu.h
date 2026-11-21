#pragma once 
#include <string>
#include <vector>
#include "grille.h"

using namespace std;

class Jeu
{
private:
    int delai;
    Grille grille;
    
public:
    Jeu(int d, int l, int h);

    Jeu(const string& nomFichier,int d=150);

    void executer();
};