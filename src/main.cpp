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
#include "consolle.h"
#include "GUI.h"
#include "tests.h"


using namespace std;

int  main()
{
    SetConsoleOutputCP(65001);
    int testExitCode = 0;
    while (true)
    {
        cout << "----- mode de jeu ----- :" << endl;
        cout << "0 -> quitter" << endl;
        cout << "1 -> mode console" << endl;
        cout << "2 -> mode graphique" << endl;
        cout << "3 -> mode test unitaire" << endl;
        cout << "choisissez le mode de jeu : ";
        int mode;
        if (!(cin >> mode)) {
            if (cin.eof()) {
                return 1;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Nom de mode invalide." << endl;
            continue;
        }

        if (mode == 0) {
            return testExitCode;
        }
        if (mode == 3) //mode test unitaire
        {
            testExitCode = lancerTests() ? 0 : 1;
            cout << "Appuyez sur Entree pour revenir au menu..." << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            continue;
        }

        unique_ptr<Afficheur> afficheur;

        if (mode == 1) //mode console
        {
            afficheur = make_unique<Consolle>();
        }
        else if (mode == 2) //mode graphique
        {
            afficheur = make_unique<GUI>();
        }
        else
        {
            cout << "Nom de mode invalide." << endl;
            continue;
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

        Fichier f(nomfichier);
        if (!f.lire()) {
            cerr << "Erreur lors de la lecture du fichier." << endl;
            return 1;
        }

        int lignes = f.getLignes();
        int colonnes = f.getColonnes();
        vector<vector<int>> matrice = f.getMatrice();

        Jeu game(delai, nb_iterations, lignes, colonnes, matrice, move(afficheur), nomfichier);
        game.executer();
    }
}
//fin 