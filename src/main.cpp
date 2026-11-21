#include <windows.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <memory>
#include <utility>
#include "cellule.h"
#include "grille.h"
#include "fichier.h"
#include "jeu.h"
#include "afficheur_console.h"
#include "afficheur_sfml.h"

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

    int modeAffichage = 0;
    while (modeAffichage != 1 && modeAffichage != 2)
    {
        cout << "Choisir l'affichage (1 = console, 2 = SFML) : ";
        if (!(cin >> modeAffichage))
        {
            cerr << "Erreur: choix de l'affichage invalide." << endl;
            return 1;
        }
    }

    // pointer unique car class abstraite donc on ne peut pas creer un objet avec un new
    // le delete est de plus automatic sur un pointer unique
    // sinon on aurait du faire: 
    // Afficheur* afficheur = new AfficheurConsole(); ou new AfficheurSFML();
    // afficheur->afficher();
    //delete afficheur;
    unique_ptr<Afficheur> afficheur; 
    if (modeAffichage == 1)
    {
        afficheur = make_unique<AfficheurConsole>();
    }
    else
    {
        afficheur = make_unique<AfficheurSFML>();
    }

    // un unique pointer ne peut etre copie ce pointer est cree ds main et apartien a main
    // on doit donc utiliser move pour transferer la propriete du unique pointer.
    Jeu game(nomfichier, delai, move(afficheur));

    //Jeu game(delai, lignes, colonnes, matrice);
    // definition du delai, et de la taille
    game.executer();

return 0;
}
//fin 