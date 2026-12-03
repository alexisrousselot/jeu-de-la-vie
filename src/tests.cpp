#include <iostream>
#include <vector>
#include "tests.h"
#include "grille.h"

using namespace std;

// Affiche une grille (matrice de 0 et de 1) avec un titre
static void afficherMatrice(const string& titre, const vector<vector<int>>& matrice)
{
    cout << titre << endl;
    for (size_t i = 0; i < matrice.size(); i++)
    {
        for (size_t j = 0; j < matrice[i].size(); j++)
        {
            cout << matrice[i][j] << " ";
        }
        cout << endl;
    }
}

bool testerGrille(const vector<vector<int>>& depart, int nbIterations,
                  const vector<vector<int>>& attendue)
{
    if (depart.empty() || depart[0].empty())
    {
        return false;   // grille de depart invalide
    }
    int hauteur = depart.size();      // nombre de lignes
    int largeur = depart[0].size();   // nombre de colonnes

    Grille grille(largeur, hauteur, depart);   // on cree la grille de depart

    afficherMatrice("Grille d'entree :", depart);   // affichage de la grille d'entree

    for (int i = 0; i < nbIterations; i++)
    {
        grille.evolution();                    // on joue nbIterations iterations
    }

    vector<vector<int>> obtenue = grille.getMatrice();

    cout << "Grille de sortie apres " << nbIterations << " iteration(s) :" << endl;
    afficherMatrice("", obtenue);                   // affichage de la grille de sortie

    return obtenue == attendue;                // on compare avec la grille attendue
}

// Affiche le resultat d'un test et le retourne
static bool verifier(const string& nom, bool resultat)
{
    if (resultat) { cout << "[OK]    " << nom << endl; }
    else          { cout << "[ECHEC] " << nom << endl; }
    return resultat;
}

bool lancerTests()
{
    // Un clignotant : une barre de 3 cellules qui tourne (periode 2)
    vector<vector<int>> clignotant = {
        {0,0,0,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,0,0,0} };
    vector<vector<int>> clignotant1 = {
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,1,1,1,0},
        {0,0,0,0,0},
        {0,0,0,0,0} };

    // Le meme clignotant dans une grille rectangulaire (5 lignes, 7 colonnes)
    vector<vector<int>> rectangle = {
        {0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0},
        {0,0,1,1,1,0,0},
        {0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0} };
    vector<vector<int>> rectangle1 = {
        {0,0,0,0,0,0,0},
        {0,0,0,1,0,0,0},
        {0,0,0,1,0,0,0},
        {0,0,0,1,0,0,0},
        {0,0,0,0,0,0,0} };

    // Un bloc : un carre qui ne bouge jamais
    vector<vector<int>> bloc = {
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0} };

    // Un planeur : il se deplace d'une case en diagonale toutes les 4 iterations
    vector<vector<int>> planeur = {
        {0,0,0,0,0,0,0,0},
        {0,0,1,0,0,0,0,0},
        {0,0,0,1,0,0,0,0},
        {0,1,1,1,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0} };
    vector<vector<int>> planeur4 = {
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,1,0,0,0,0},
        {0,0,0,0,1,0,0,0},
        {0,0,1,1,1,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0} };


    bool toutEstBon = true;
    if (!verifier("clignotant, 1 iteration", testerGrille(clignotant, 1, clignotant1))) toutEstBon = false;
    if (!verifier("clignotant, 2 iterations", testerGrille(clignotant, 2, clignotant))) toutEstBon = false;
    if (!verifier("clignotant, grille rectangulaire", testerGrille(rectangle, 1, rectangle1))) toutEstBon = false;
    if (!verifier("bloc, 10 iterations", testerGrille(bloc, 10, bloc))) toutEstBon = false;
    if (!verifier("planeur, 4 iterations", testerGrille(planeur, 4, planeur4))) toutEstBon = false;

    return toutEstBon;
}