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
    if (flux) {
        
        
        // L'opérateur >> passe automatiquement les espaces et retours à la ligne
        flux >> lignes >> colonnes; // Lecture des dimensions de la grille depuis le fichier

        // Préparation de la matrice selon la taille lue
        matrice.assign(lignes, vector<int>(colonnes, 0));

        // 4. Lecture des données de la grille, case par case
        for (int i = 0; i < lignes; ++i) {
            for (int j = 0; j < colonnes; ++j) {
                flux >> matrice[i][j];
            }
        }

        // 5. Fermeture propre du fichier une fois les opérations terminées
        flux.close();
       
        return true; 
        
    } else {
        // Utilisation de cerr (la sortie standard des erreurs) comme indiqué dans le tutoriel
        cerr << "Impossible d'ouvrir le fichier !" << endl;
        return false;
    } 
}

// _____________________| GETTERS |_____________________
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

string Fichier::getNomFichier() const 
{
    return nomFichier;
}
