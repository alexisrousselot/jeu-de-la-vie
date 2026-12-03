#include "fichier.h"
#include <fstream>
#include <iostream>
using namespace std;

// _____________________| CONSTRUCTEUR |_____________________

Fichier::Fichier(const string& nom) : nomFichier(nom), lignes(0), colonnes(0) {}

// _____________________| LECTURE DU FICHIER |_____________________

bool Fichier::lire() {
    // 1. Déclaration du flux et ouverture en lecture
    // On utilise .c_str() car nomFichier est un string, et ios::in pour le mode lecture
    ifstream flux(nomFichier.c_str(), ios::in);

    // 2. Vérification que l'ouverture a bien fonctionné
    if (!flux) {
        // Utilisation de cerr (la sortie standard des erreurs) comme indiqué dans le tutoriel
        cerr << "Impossible d'ouvrir le fichier !" << endl;
        return false;
    }

    // 3. Lecture des dimensions de la grille (1ère ligne du fichier)
    flux >> lignes >> colonnes;
    if (!flux || lignes <= 0 || colonnes <= 0) {
        cerr << "Dimensions invalides sur la premiere ligne du fichier !" << endl;
        lignes = 0;
        colonnes = 0;
        return false;
    }

    // Préparation de la matrice selon la taille lue
    matrice.assign(lignes, vector<int>(colonnes, 0));

    // 4. Lecture des données de la grille, case par case (seuls 0 et 1 sont acceptés)
    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            int valeur;
            if (!(flux >> valeur) || (valeur != 0 && valeur != 1)) {
                cerr << "Valeur invalide ou manquante (ligne " << i + 1
                     << ", colonne " << j + 1 << ") : seuls 0 et 1 sont acceptes." << endl;
                matrice.clear();
                lignes = 0;
                colonnes = 0;
                return false;
            }
            matrice[i][j] = valeur;
        }
    }

    // 5. Fermeture propre du fichier une fois les opérations terminées
    flux.close();
    return true;
}

// _____________________| GETTERS |_____________________
string Fichier::getNom() const
{
    return nomFichier;
}

int Fichier::getLignes() const 
{
    return lignes;
}

int Fichier::getColonnes() const 
{
    return colonnes;
}

vector<vector<int>> Fichier::getMatrice() const 
{
    return matrice;
}
