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
    
    cout << "Jeu de la Vie" << endl;  
    cout << "-------------------" << endl;  
    string nomfichier;
    cout << "entrer le nom du fichier source : ";
    cin >> nomfichier;
    Fichier f(nomfichier);
    


    Jeu game(1000,10,5);//definition du delai en ms
    game.executer();

return 0;
}

//fin 