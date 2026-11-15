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


//affichage de la grille
void Grille :: afficher() 
    {
        cout << "\033[H\033[J"<< flush;
        for(int j=0;j<HAUTEUR;j++)
        {
            for(int i=0;i<LARGEUR;i++)
            {
                if (cellule[i][j].getCellule() == false) 
                {
                   
                    //cout << "□ " ;
                   cout << "0 " ;
                }
                else 
                {
                   // cout << "■ " ;
                    cout << "1 " ;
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
int Grille :: calcul_voisin(int x,int y)
    {
        
        int nb_voisin=0;
       
        for(int j=-1;j<=1;j++)
        {
           
            for(int i=-1;i<=1;i++)
            {
                int X=(x+i+LARGEUR)%LARGEUR;
                
                int Y=(y+j+HAUTEUR)%HAUTEUR;
            
                
                if(i==0 && j==0) {continue;}
                if(cellule[X][Y].getCellule() ==true)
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