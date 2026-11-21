#pragma once 
#include <string>
#include <vector>
#include "afficheur.h"
#include "grille.h"

using namespace std;

class Jeu
{
private:
    int delai;
    Grille grille;
    Afficheur afficheur;
    
public:
    Jeu(int d, int l, int h);

    Jeu(const string& nomFichier,int d=150);

    void executer();
};