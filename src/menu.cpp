#include "menu.h"
#include <iostream>
#include <limits>
#include <vector>
#include <utility>
#include <memory>
#include "grille.h"
#include "jeu.h"
#include "console.h"
#include "GUI.h"
#include "test.h"

using namespace std;

// _____________________| CONSTRUCTEUR |_____________________

Menu::Menu(const string& fichierInitial) : fichierInitial(fichierInitial) {}

// _____________________| AFFICHAGE & SAISIE DU MENU |_____________________

int Menu::choisirMode()
{
    cout << "_________| mode de jeu |______ : " << endl;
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
            return mode; // Choix valide (0, 1, 2 ou 3)
        }
        if (cin.eof()) // au cas ou l'utilisateur ferme le programme avec ctrl+z
        {
            return -1;
        }

        cerr << "Erreur : option invalide, veuillez entrer 0, 1, 2 ou 3." << endl;
        cin.clear();             // Débloque cin si des lettres ont été tapées
        cin.ignore(10000, '\n'); // Vide le reste de la ligne incorrecte
    }
}

// _____________________| LECTURE DU FICHIER SOURCE |_____________________

Fichier Menu::chargerFichier()
{
    cout << " [ Bienvenue sur le Jeu de la Vie ] " << endl;
    cout << "-------------------------------------" << endl;

    string nomfichier;
    Fichier f(nomfichier);

    if (!fichierInitial.empty()) // fichier donne en parametre du programme : on l'essaie une seule fois
    {
        f = Fichier(fichierInitial);
        fichierInitial.clear();
        if (f.lire())
        {
            return f;
        }
        cerr << "fichier invalide, veuillez en saisir un autre" << endl;
    }

    while (true) // lecture du fichier de depart
    {
        cout << "entrer le nom du fichier source (.txt): ";
        if (!(cin >> nomfichier))
        {
            return Fichier("");
        }
        f = Fichier(nomfichier);

        if (f.lire()) // verifie que la lecture ai reussi
        {
            return f; // nom fichier valide
        }
        cerr << "fichier invalide" << endl;
        cin.clear();             // Débloque cin si des lettres ont été tapées
        cin.ignore(10000, '\n'); // Vide le reste de la ligne incorrecte
    }
}

// _____________________| SAISIE DES PARAMETRES |_____________________

int Menu::demanderIterations()
{
    int nb_iterations = 0;
    while (true)
    {
        cout << " Entrez le nombre d'iterations  : ";
        if (cin >> nb_iterations && nb_iterations > 0)
        {
            return nb_iterations; // Nombre d'itérations valide (> 0)
        }
        if (cin.eof())
        {
            return -1;
        }

        cerr << "Erreur : veuillez entrer un nombre d'iterations entier positif." << endl;
        cin.clear();             // Débloque cin si des lettres ont été tapées
        cin.ignore(10000, '\n'); // Vide le reste de la ligne incorrecte
    }
}

int Menu::demanderDelai()
{
    int delai = 0;
    while (true)
    {
        cout << " Entrez le delai (en ms) : ";
        if (cin >> delai && delai >= 0)
        {
            return delai; // Délai valide (>= 0)
        }
        if (cin.eof())
        {
            return -1;
        }

        cerr << "Erreur : veuillez entrer un delai entier positif ou nul." << endl;
        cin.clear();             // Débloque cin si des lettres ont été tapées
        cin.ignore(10000, '\n'); // Vide le reste de la ligne incorrecte
    }
}

int Menu::demanderTorique()
{
    int torique = 0;
    while (true)
    {
        cout << " Grille torique ? (1 = oui, 0 = non) : ";
        if (cin >> torique && (torique == 0 || torique == 1))
        {
            return torique; // Choix valide (0 ou 1)
        }
        if (cin.eof())
        {
            return -1;
        }

        cerr << "Erreur : veuillez entrer 0 ou 1." << endl;
        cin.clear();             // Débloque cin si des lettres ont été tapées
        cin.ignore(10000, '\n'); // Vide le reste de la ligne incorrecte
    }
}

// _____________________| BOUCLE PRINCIPALE DU MENU |_____________________

int Menu::lancer()
{
    int testExitCode = 0;

    while (true)
    {
        int mode = choisirMode();
        if (mode == -1)
        {
            return 1;
        }

// _____________________| CHOIX DU MODE |_____________________

        unique_ptr<Afficheur> afficheur; // ptr inteligeant vers l'objet de type afficheur (comme new mais evite les fuites de memoire)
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

// _____________________| PARAMETRES & LANCEMENT DU JEU |_____________________

        Fichier f = chargerFichier();
        if (f.getLignes() == 0)
        {
            return 1;
        }

        int nb_iterations = demanderIterations();
        if (nb_iterations == -1)
        {
            return 1;
        }

        int delai = demanderDelai();
        if (delai == -1)
        {
            return 1;
        }

        int torique = demanderTorique();
        if (torique == -1)
        {
            return 1;
        }

        // Dimensions et cellules lues dans le fichier.
        int lignes = f.getLignes();
        int colonnes = f.getColonnes();
        vector<vector<int>> matrice = f.getMatrice();

        Jeu game(delai, nb_iterations, lignes, colonnes, matrice, move(afficheur), f.getNom(), torique == 1);
        game.executer();
    }
}
