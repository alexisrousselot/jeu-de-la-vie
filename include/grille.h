#pragma once
#include <vector>
#include <memory>
#include "cellule.h"
#include "regle.h"

using namespace std;

// _____________________| CLASSE GRILLE |_____________________

class Grille
{
    private:
    int LARGEUR ;
    int HAUTEUR ;
    vector<vector<Cellule>> cellule;
    bool torique = false;                                       // grille torique (bonus) ou non
    shared_ptr<const Regle> regle = make_shared<RegleConway>(); // regle d'evolution (Conway par defaut)
    
    int calcul_voisin(int x,int y);
    
    public:
    //constructeur
    Grille() = default;
    Grille(int l,int h);
    Grille(int largeur, int hauteur, const vector<vector<int>>& matrice);

    void evolution();
    vector<vector<int>> getMatrice();
    void inverserCellule(int x, int y);

    void setTorique(bool actif);
    void setRegle(shared_ptr<const Regle> nouvelleRegle);

    int getLargeur() const;
    int getHauteur() const;
    bool estVivante(int x, int y) const;

};
