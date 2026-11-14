#include <iostream>
#include <thread>
#include <chrono>

using namespace std;

// Class Cellule
class Cellule
{
    private:
    bool Vivant;

    public:
    //getter
    bool getCellule()
    {
        return Vivant;
    }
    //setter
    void setCellule(bool state)
    {
        Vivant=state;
    }
};

//classe jeu
class jeu
{
    public:
    static constexpr int LARGEUR = 10;
    static constexpr int HAUTEUR = 5;
    bool grille[LARGEUR][HAUTEUR];

    //constructeur jeu
    jeu()
    {
        for(int j=0;j<HAUTEUR;j++)
        {
            for(int i=0;i<LARGEUR;i++)
            {
                grille[i][j]=false;
            }//for j

        }//for i
    }

    //affichage de la grille
    void afficher() 
    {
        for(int j=0;j<HAUTEUR;j++)

        {
            for(int i=0;i<LARGEUR;i++)
            {
                if (grille[i][j] == false) 
                {
                    cout << "□ " ;
                }
                else 
                {
                    cout << "■ " ;
                }
                
            }//for j
            cout << endl ;
        }
        cout << endl ;
    }

    //creation du motif
    void motif()
    {
        grille[3][2] = true;
        grille[4][2] = true;
        grille[5][2] = true;  
    }

    //calcul du nombre de voisins
    int calcul_voisin(int x,int y)
    {
        
        int nb_voisin=0;
       
        for(int j=-1;j<=1;j++)
        {
           
            for(int i=-1;i<=1;i++)
            {
                int X=(x+i+LARGEUR)%LARGEUR;
                
                int Y=(y+j+HAUTEUR)%HAUTEUR;
            
                
                if(i==0 && j==0) {continue;}
                if(grille[X][Y]==true)
                {
                    nb_voisin ++ ;           
                }

            }//for i
        }//for j

    return nb_voisin;
    }
    
    void evolution()
    {
        bool grille_temp[LARGEUR][HAUTEUR];
        for(int j=0;j<HAUTEUR;j++)
        {
            for(int i=0;i<LARGEUR;i++)
            {
                int nb_voisin = calcul_voisin(i,j);
                
                if (grille[i][j]==true) //si la cellule est vivante
                {
                    if (nb_voisin == 2 || nb_voisin ==3) {grille_temp[i][j] = true;} //reste vivante
                    else {grille_temp[i][j] = false;} //meurt 
                }
                
                else //si la cellule est morte
                {
                    if (nb_voisin == 3) {grille_temp[i][j] = true;} //deviens vivante
                    else {grille_temp[i][j] = false;} //reste morte 
                }

            }//for j

        }//for i
        
        for(int j=0;j<HAUTEUR;j++)
        {
            for(int i=0;i<LARGEUR;i++)
            {  
            grille[i][j] = grille_temp[i][j];
            } 
        }
    }
 
};//class


int  main()
{

    cout << "Jeu de la Vie" << endl;  
    cout << "-------------------" << endl;  


    jeu game;
    //grille oriiginale vide
    game.afficher();

    //motif d'entrée
    game.motif();
    game.afficher();

    //motif calculé
    game.evolution();
    game.afficher();

return 0;
}