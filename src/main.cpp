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
    SetConsoleOutputCP(65001);
    cout << "Jeu de la Vie" << endl;  
    cout << "-------------------" << endl;  
    string nomfichier;
    cout << "entrer le nom du fichier source : ";
    cin >> nomfichier;
    cout << "entrer le delai (en ms) : ";
    
    int delai;
    cin >> delai;
    Fichier f(nomfichier);
    
    // lire() charge les dimensions et les cellules dans f.
    if (!f.lire()) {
        cerr << "Erreur lors de la lecture du fichier." << endl;
        return 1; // Retourne une erreur si le fichier n'a pas pu être lu
    }

    // Dimensions et cellules lues dans le fichier.
    int lignes = f.getLignes();
    int colonnes = f.getColonnes();
    vector<vector<int>> matrice = f.getMatrice();

    Jeu game(delai, lignes, colonnes, matrice);
    // definition du delai, et de la taille
    game.executer();

return 0;
}
//fin 