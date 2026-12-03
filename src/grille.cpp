#include "grille.h"
#include "cellule.h"
#include <iostream>
#include <vector>

using namespace std;

// _____________________| CONSTRUCTEURS |_____________________

 Grille :: Grille(int l, int h)
 {
    LARGEUR = l;
    HAUTEUR = h;
    cellule = vector<vector<Cellule>>(l, vector<Cellule>(h));
 } 

Grille :: Grille(int largeur, int hauteur, const vector<vector<int>>& matrice)
    : LARGEUR(largeur), HAUTEUR(hauteur),
      cellule(largeur, vector<Cellule>(hauteur))
{
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            cellule[x][y].setCellule(matrice[y][x] == 1);
        }
    }
}

// _____________________| GETTERS & SETTERS |_____________________

int Grille :: getLargeur() const {return LARGEUR;}
int Grille :: getHauteur() const {return HAUTEUR;}
bool Grille :: estVivante(int x,int y) const {return cellule[x][y].getCellule();}

void Grille :: setTorique(bool actif) {torique = actif;}
void Grille :: setRegle(shared_ptr<const Regle> nouvelleRegle) {regle = nouvelleRegle;}

// _____________________| CALCUL DES VOISINS |_____________________

int Grille :: calcul_voisin(int x,int y)
    {

        int nb_voisin=0;
       
        for(int j=-1;j<=1;j++)
        {
           
            for(int i=-1;i<=1;i++)
            {
                //on ne compte pas la cellule elle meme (0.0)
                if(i==0 && j==0) {continue;}

                int X = x+i;
                int Y = y+j;

                if (torique)
                {
                    X=(X+LARGEUR)%LARGEUR;//on utilise le modulo pour que la grille soit torique
                    Y=(Y+HAUTEUR)%HAUTEUR;
                }
                else if (X<0 || X>=LARGEUR || Y<0 || Y>=HAUTEUR)
                {
                    continue;//grille classique : pas de voisin en dehors de la grille
                }

                if(cellule[X][Y].getCellule() ==true)
                {
                    nb_voisin ++ ;           
                }

            }//for i
        }//for j

        return nb_voisin;
    }   

// _____________________| EVOLUTION DE LA GRILLE |_____________________

void Grille :: evolution()
    {
        vector<vector<Cellule>> grille_temp = cellule;
        for(int j=0;j<HAUTEUR;j++)
        {
            for(int i=0;i<LARGEUR;i++)
            {
                int nb_voisin = calcul_voisin(i,j);
                bool vivante = cellule[i][j].getCellule();

                //c'est la regle (hierarchie Regle) qui decide de l'etat suivant
                grille_temp[i][j].setCellule(regle->etatSuivant(vivante, nb_voisin));

            }//for i

        }//for j
        
        cellule = grille_temp;
    }

// _____________________| EXPORT & EDITION |_____________________

vector<vector<int>> Grille::getMatrice()
{
    vector<vector<int>> matrice(HAUTEUR, vector<int>(LARGEUR, 0));

    for (int y = 0; y < HAUTEUR; ++y)
    {
        for (int x = 0; x < LARGEUR; ++x)
        {
            if (cellule[x][y].getCellule() == true)
            {
                matrice[y][x] = 1;
            }
        }
    }

    return matrice;
}

void Grille :: inverserCellule(int x, int y) //inverse la case
{
    if ( x<0 || x>=LARGEUR || y<0 || y>=HAUTEUR ) //verifie que le clic est dans la grille
    {
        return;
    }
    cellule[x][y].inverser(); // vivant -> mort / mort -> vivant (polymorphisme)
}
