#include "fichier.h"
#include <fstream>
#include <iostream>
using namespace std;

// Constructeur : initialise le nom du fichier et met les dimensions à 0
Fichier::Fichier(const string& nom) : nomFichier(nom), lignes(0), colonnes(0) {}

// Méthode de lecture du fichier selon la structure du tutoriel
bool Fichier::lire() {
    // 1. Déclaration du flux et ouverture en lecture
    // On utilise .c_str() car nomFichier est un string, et ios::in pour le mode lecture
    ifstream flux(nomFichier.c_str(), ios::in);

    // 2. Vérification que l'ouverture a bien fonctionné
    if (flux) {
        
        // 3. Lecture des deux premiers éléments (les dimensions)
        // L'opérateur >> passe automatiquement les espaces et retours à la ligne
        flux >> lignes >> colonnes;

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

// --- Implémentation des Getters (inchangés) ---
int Fichier::getLignes() const {//
    return lignes;
}

int Fichier::getColonnes() const { //
    return colonnes;
}

vector<vector<int>> Fichier::getMatrice() const {
    return matrice;
}