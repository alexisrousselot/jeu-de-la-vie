#include <windows.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include<utility>
#include <memory>
#include "cellule.h"
#include "grille.h"
#include "fichier.h"
#include "jeu.h"
#include "consolle.h"
#include "GUI.h"
#include "tests.h"


using namespace std;

int  main()
{
    SetConsoleOutputCP(65001);
    cout  << "----- mode de jeu ----- : " << endl;
    cout << "1 -> mode console" << endl;
    cout << "2 -> mode graphique" << endl;
    cout << "3 -> mode test unitaire" << endl;
    cout  << "choisissez le mode de jeu : ";
    int mode;
    cin >> mode;
    if (mode == 3) //mode test unitaire
    {
        bool ok = lancerTests();
        cout << "Appuyez sur Entree pour quitter..." << endl;
        cin.ignore();
        cin.get();
        if (ok) { return 0; }
        return 1;
    }
    
    unique_ptr<Afficheur> afficheur;

    if (mode == 1) //mode console
    {
        afficheur = make_unique<Consolle>();

    }
    else //mode graphique
    {
        afficheur = make_unique<GUI>();
    }


    cout << "Jeu de la Vie" << endl;  
    cout << "-------------------" << endl;
    
    string nomfichier;
    cout << "entrer le nom du fichier source : ";
    cin >> nomfichier;
    
    cout << "entrez le nombre d'iterations : ";
    int nb_iterations;
    cin >> nb_iterations;
    
    cout << "entrer le delai (en ms) : ";
    int delai;
    cin >> delai;
    
    Fichier f(nomfichier); // Création d'une instance de la classe Fichier avec le nom du fichier fourni par l'utilisateur
    
    // lire() charge les dimensions et les cellules dans f.
    if (!f.lire()) {
        cerr << "Erreur lors de la lecture du fichier." << endl;
        return 1; // Retourne une erreur si le fichier n'a pas pu être lu
    }

    // Dimensions et cellules lues dans le fichier.
    int lignes = f.getLignes();
    int colonnes = f.getColonnes();
    vector<vector<int>> matrice = f.getMatrice();

    Jeu game(delai, nb_iterations, lignes, colonnes, matrice,move(afficheur));
    // definition du delai, du nombre d'itérations, et de la taille

    game.executer();

return 0;
}
//fin 