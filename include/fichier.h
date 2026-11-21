#pragma once

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Fichier {

public:
    // Methode pour lire le fichier et remplir une matrice de boolean passage de param par reference
    // static est utile pour appelle de n'importe quel fichier la fonction sans creer un objet Fichier
    // donc nous n avons pas besoin de constructeur du coup, le seul appel est ds jeu.cpp
    static bool chargerGrille(const string& nomFichier, 
                      int& largeurOut, 
                      int& hauteurOut , 
                      vector<vector<bool>>& donneesOut);

};

