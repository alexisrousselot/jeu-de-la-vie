#include "grille.h"
#include "cellule.h"
#include <iostream>
#include <vector>

using namespace std;

//constructeur
 Grille :: Grille(int l, int h)
 {
    LARGEUR = l;
    HAUTEUR = h;
    cellule = vector<vector<Cellule>>(l, vector<Cellule>(h));
 }

Grille::Grille(int largeur, int hauteur, const vector<vector<int>>& matrice)
    : LARGEUR(largeur), HAUTEUR(hauteur),
      cellule(largeur, vector<Cellule>(hauteur))
{
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            cellule[x][y].setCellule(matrice[y][x] == 1);
        }
    }
}

//affichage de la grille
void Grille :: afficher() 
    {
        cout << "\033[H\033[J"<< flush;
        for(int j=0; j<HAUTEUR; j++)
        {
            for(int i=0; i<LARGEUR; i++)
            {
                if (cellule[i][j].getCellule() == false) 
                {
                   
                    cout << "\u2591\u2591" ;//affichage d'un carré vide
                   //cout << "0 " ;
                }
                else 
                {
                    cout << "\u2588\u2588" ;//affichage d'un carré plein
                    //cout << "1 " ;
                }
                
            }//for j
            cout << endl ;
        }
        cout << endl ;
    }

//creation du motif
void Grille :: motif()
    {
        cellule[3][2].setCellule(true);
        cellule[4][2].setCellule(true);
        cellule[2][2].setCellule(true); 
    }

//calcul du nombre de voisins
int Grille :: calcul_voisin(int x,int y)// 
    {
        
        int nb_voisin=0;
       
        for(int j=-1;j<=1;j++)
        {
           
            for(int i=-1;i<=1;i++)
            {
                int X=(x+i+LARGEUR)%LARGEUR;//on utilise le modulo pour que la grille soit torique
                
                int Y=(y+j+HAUTEUR)%HAUTEUR;
            
                //on ne compte pas la cellule elle meme
                if(i==0 && j==0) {continue;}
                if(cellule[X][Y].getCellule() ==true)//
                {
                    nb_voisin ++ ;           
                }

            }//for i
        }//for j

    return nb_voisin;
    }   

//calcul du motif suivant (evolution)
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