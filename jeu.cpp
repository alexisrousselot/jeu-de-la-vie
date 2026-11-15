#include <iostream>
#include <thread>
#include <chrono>
#include <vector>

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
   
    //constructeur
    Cellule(){Vivant=false;}
};

//classe jeu
class Grille
{
    public:
    static constexpr int LARGEUR = 10;
    static constexpr int HAUTEUR = 5;
    // bool grille[LARGEUR][HAUTEUR];
    vector<vector<Cellule>> cellule;
    
    //constructeur de la grille --> Crée un tableau de 'LARGEUR' colonnes, contenant chacune 'HAUTEUR' lignes
    Grille(){cellule = vector<vector<Cellule>>(LARGEUR, vector<Cellule>(HAUTEUR));}

    //affichage de la grille
    void afficher() 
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
    void motif()
    {
        cellule[3][2].setCellule(true);
        cellule[4][2].setCellule(true);
        cellule[5][2].setCellule(true); 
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
                if(cellule[X][Y].getCellule() ==true)
                {
                    nb_voisin ++ ;           
                }

            }//for i
        }//for j

    return nb_voisin;
    }
    
    void evolution()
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
 
};//class



// Class Jeu
class Jeu
{
private:
int delai;
Grille grille;

public:
Jeu(int d){delai=d;}

void executer()
    {
    grille.motif();
    int iteration=0;   
    while(1)
        {
        
            grille.evolution();
            grille.afficher();
            cout<<endl; 
            cout  <<"ITERATION  = "<<iteration<<endl;
            this_thread::sleep_for(chrono::milliseconds(delai));
            iteration++;
        }
    }
};


int  main()
{
    
    cout << "Jeu de la Vie" << endl;  
    cout << "-------------------" << endl;  

    Jeu game(1000);//definition du delai en ms
    game.executer();

return 0;
}