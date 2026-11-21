#pragma once 
#include <memory>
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
    std::unique_ptr<Afficheur> afficheur;
    
public:
    Jeu(int d, int l, int h);

    Jeu(const string& nomFichier, int d = 150,
        std::unique_ptr<Afficheur> afficheur = {});

    void executer();
};