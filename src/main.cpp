#include <windows.h>
#include <iostream>
#include <limits>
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
    SetConsoleOutputCP(65001);//configure  pour utiliser l'encodage UTF-8 (accents + car speciaux)
    int testExitCode = 0;

    while (true)
    {
// _____________________| AFFICHAGE & SAISIE DU MENU |_____________________

        cout  << "_________| mode de jeu |______ : " << endl;
        cout << "1 > mode console" << endl;
        cout << "2 > mode graphique" << endl;
        cout << "3 > mode test unitaire" << endl;
        cout << "[ 0 > pour quitter ]" << endl;
        
        int mode = 0;
         
        while (true)
        {
            cout << "choisissez le mode de jeu : ";
            if (cin >> mode && (mode >= 0 && mode <= 3))
            {
                break; // Choix valide (0, 1, 2 ou 3) : on sort de la boucle
            }
            if (cin.eof())// au cas ou l'utilisateur ferme le programme avec ctrl+z
            {
                return 1;
            }

            cerr << "Erreur : option invalide, veuillez entrer 0, 1, 2 ou 3." << endl;
            cin.clear();               // Débloque cin si des lettres ont été tapées
            cin.ignore(10000, '\n');   // Vide le reste de la ligne incorrecte
        }

// _____________________| CHOIX DU MODE |_____________________

        unique_ptr<Afficheur> afficheur; //ptr inteligeant vers l'objet de type afficheur (comme new mais evite les fuites de memoire)
        switch (mode)
        {
            case 0: // quitter
                return testExitCode;

            case 1: // mode console
                afficheur = make_unique<Console>();
                break;

            case 2: // mode graphique
                afficheur = make_unique<GUI>();
                break;

            case 3: // mode test unitaire
                testExitCode = lancerTests() ? 0 : 1;
                cout << "Appuyez sur Entree pour revenir au menu..." << endl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.get();
                continue;
        }    

// _____________________| LECTURE DU FICHIER SOURCE |_____________________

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

// _____________________| PARAMETRES & LANCEMENT DU JEU |_____________________
        
        int nb_iterations = 0;
        while (true)
        {
            cout << " Entrez le nombre d'iterations  : ";
            if (cin >> nb_iterations && nb_iterations > 0)
            {
                break; // Nombre d'itérations valide (> 0) : on sort
            }
            if (cin.eof())
            {
                return 1;
            }

            cerr << "Erreur : veuillez entrer un nombre d'iterations entier positif." << endl;
            cin.clear();               // Débloque cin si des lettres ont été tapées
            cin.ignore(10000, '\n');   // Vide le reste de la ligne incorrecte
        }
        
        int delai = 0;
        while (true)
        {
            cout << " Entrez le delai (en ms) : ";
            if (cin >> delai && delai >= 0)
            {
                break; // Délai valide (>= 0) : on sort
            }
            if (cin.eof())
            {
                return 1;
            }

            cerr << "Erreur : veuillez entrer un delai entier positif ou nul." << endl;
            cin.clear();               // Débloque cin si des lettres ont été tapées
            cin.ignore(10000, '\n');   // Vide le reste de la ligne incorrecte
        }
        
        // Dimensions et cellules lues dans le fichier.
        int lignes = f.getLignes();
        int colonnes = f.getColonnes();
        vector<vector<int>> matrice = f.getMatrice();

        Jeu game(delai, nb_iterations, lignes, colonnes, matrice, move(afficheur));
        // definition du delai, du nombre d'itérations, et de la taille

        game.executer();
    }
}
