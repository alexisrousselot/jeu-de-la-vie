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
#include "console.h"
#include "GUI.h"
#include "test.h"


using namespace std;

int  main()
{
    SetConsoleOutputCP(65001);
    cout  << "_________| mode de jeu |______ : " << endl;
    cout << "1 > mode console" << endl;
    cout << "2 > mode graphique" << endl;
    cout << "3 > mode test unitaire" << endl;
    int mode = 0;
     
    while (true)
    {
        cout << "choisissez le mode de jeu : ";
        if (cin >> mode && (mode >= 1 && mode <= 3))
        {
            break; // Choix valide (1, 2 ou 3) : on sort de la boucle
        }

        cerr << "Erreur : option invalide, veuillez entrer 1, 2 ou 3." << endl;
        cin.clear();               // Débloque cin si des lettres ont été tapées
        cin.ignore(10000, '\n');   // Vide le reste de la ligne incorrecte
    }
    
    unique_ptr<Afficheur> afficheur;

    if (mode == 1) //mode console
    {
        afficheur = make_unique<Console>();
    }
    
    else if (mode == 2) //mode graphique
    {
        afficheur = make_unique<GUI>();
    }
    
    else if (mode == 3 ) //mode test unitaire
    {
        bool ok = lancerTests();
        cout << "Appuyez sur Entree pour quitter..." << endl;
        cin.ignore();
        cin.get();
        if (ok) { return 0;}
        return 1;
    }


    cout << " [ Bienvenue sur le Jeu de la Vie ] " << endl;  
    cout << "-------------------------------------" << endl;
    
    string nomfichier;
    Fichier f(nomfichier);
    
    while (true) //lecture du fichier de depart
    {
        cout << "entrer le nom du fichier source (.txt): ";
        cin >> nomfichier; 
        f = Fichier(nomfichier);
        
        if (f.lire()) // verifie que la lecture ai reussi
        {
            break; //nom fichier valide
        }    
        cerr << "fichier invalide" << endl;
        cin.clear();               // Débloque cin si des lettres ont été tapées
        cin.ignore(10000, '\n');   // Vide le reste de la ligne incorrecte
    }
    
    
    
    
    cout << "entrez le nombre d'iterations : ";
    int nb_iterations;
    cin >> nb_iterations;
    
    cout << "entrer le delai (en ms) : ";
    int delai;
    cin >> delai;
    
    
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