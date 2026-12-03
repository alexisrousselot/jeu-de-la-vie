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

// _____________________| GETTERS |_____________________

int Grille :: getLargeur() const {return LARGEUR;}
int Grille :: getHauteur() const {return HAUTEUR;}
bool Grille :: estVivante(int x,int y) const {return cellule[x][y].getCellule();}

// _____________________| CALCUL DES VOISINS |_____________________

int Grille :: calcul_voisin(int x,int y)
    {

        int nb_voisin=0;
       
        for(int j=-1;j<=1;j++)
        {
           
            for(int i=-1;i<=1;i++)
            {
                int X=(x+i+LARGEUR)%LARGEUR;//on utilise le modulo pour que la grille soit torique
                
                int Y=(y+j+HAUTEUR)%HAUTEUR;
            
                //on ne compte pas la cellule elle meme (0.0)
                if(i==0 && j==0) {continue;}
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
                
                if (cellule[i][j].getCellule() == true) //si la cellule est vivante
                {
                    if (nb_voisin == 2 || nb_voisin ==3) {grille_temp[i][j].setCellule(true) ;} //reste vivante
                    else {grille_temp[i][j].setCellule(false);} //meurt 
                }
                
                else //si la cellule est morte
                {
                    if (nb_voisin == 3) {grille_temp[i][j].setCellule(true);} //deviens vivante
                    else {grille_temp[i][j].setCellule(false);} //reste morte 
                }
                

            }//for j

        }//for i
        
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

void Grille :: inverserCellule(int x, int y) //inverse le case 
{
    if ( x<0 || x>LARGEUR || y<0 || y>HAUTEUR ) //verifie si le curseur n'est pas en dehos de la fenetre
    {
        return;
    }
  cellule[x][y].setCellule(!cellule[x][y].getCellule()); // inverse l'etat 0->1 / 1>0  
}
