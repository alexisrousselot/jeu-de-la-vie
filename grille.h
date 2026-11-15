#pragma once
#include <vector>
#include "cellule.h"

using namespace std;
class Grille
{
    private:
    static constexpr int LARGEUR = 10;
    static constexpr int HAUTEUR = 5;
    vector<vector<Cellule>> cellule;
    int calcul_voisin(int x,int y);
    
    public:
    //constructeur
    Grille();

    void afficher();
    void motif();
    void evolution();
};