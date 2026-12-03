#pragma once
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// _____________________| CLASSE FICHIER |_____________________

class Fichier {
private:
    string nomFichier;
    int lignes;
    int colonnes;
    vector<vector<int>> matrice;

public:
    // Constructeur : prend le nom du fichier texte cible en paramètre
    Fichier(const string& nom);

    // Méthode principale de lecture basée sur ifstream
    bool lire();

    // Getters pour récupérer les informations une fois le fichier lu
    int getLignes() const;
    int getColonnes() const;
    vector<vector<int>> getMatrice() const;
    string getNomFichier() const;
};
