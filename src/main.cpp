#include <windows.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include "cellule.h"
#include "grille.h"
#include "fichier.h"
#include "jeu.h"

using namespace std;

int  main()
{
    int delai;
    string nomfichier;
 
    
    SetConsoleOutputCP(65001); // pour les char specieux des cases
    cout << "Jeu de la Vie V2_1" << endl;  
    cout << "-------------------" << endl;  

    cout << "entrer le nom du fichier source : ";
    cin >> nomfichier;
   

    cout << "entrer le delai (en ms) : ";
    cin >> delai;
 
 
    Jeu game(nomfichier,delai);

    //Jeu game(delai, lignes, colonnes, matrice);
    // definition du delai, et de la taille
    game.executer();

return 0;
}
//fin 