#pragma once
#include <vector>
#include "cellule.h"

using namespace std;
class Grille
{
private:
    int LARGEUR ;
    int HAUTEUR ;
    vector<vector<Cellule>> cellule;//
    int calcul_voisin(int x,int y);
    
public:
    //constructeur
    Grille() = default;
    Grille(int l,int h);
    Grille(int largeur, int hauteur, const vector<vector<bool>>& matrice);

    int getLargeur() const;
    int getHauteur() const;
    bool estVivante(int x, int y) const;
    void basculerCellule(int x, int y);
    void motif();
    void evolution();
};