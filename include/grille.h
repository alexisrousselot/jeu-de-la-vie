#pragma once
#include <vector>
#include "cellule.h"

using namespace std;

// _____________________| CLASSE GRILLE |_____________________

class Grille
{
    private:
    int LARGEUR ;
    int HAUTEUR ;
    vector<vector<Cellule>> cellule;
    
    int calcul_voisin(int x,int y);
    
    public:
    //constructeur
    Grille() = default;
    Grille(int l,int h);
    Grille(int largeur, int hauteur, const vector<vector<int>>& matrice);

    void motif();
    void evolution();
    vector<vector<int>> getMatrice();
    void inverserCellule(int x, int y);

    int getLargeur() const;
    int getHauteur() const;
    bool estVivante(int x, int y) const;

};
