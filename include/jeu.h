#pragma once 
#include <utility>
#include <memory>
#include "grille.h"
#include "sauvegarde.h"
#include "afficheur.h"
using namespace std;

// _____________________| CLASSE JEU |_____________________

class Jeu
{
    private:
    int delai;
    int nb_iteration;
    Grille grille;
    Sauvegarde sauvegarde;
    unique_ptr<Afficheur> ptrAfficheur;
    
    public:
    // nomFichier : fichier de depart (sert a nommer le dossier de sauvegarde)
    // torique    : true pour une grille torique (bonus), false pour une grille classique
    Jeu(int delai, int nb_iterations, int lignes, int colonnes,
    const vector<vector<int>>& matrice, unique_ptr<Afficheur>afficheur,
    const string& nomFichier, bool torique = false);

    void executer();
};
