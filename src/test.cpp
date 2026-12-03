#include <iostream>
#include <vector>
#include "test.h"
#include "grille.h"

using namespace std;

// _____________________| AFFICHAGE D'UNE GRILLE DE TEST |_____________________

// Affiche une matrice de 0 et 1 dans le terminal (comme en mode console, mais sans effacer l'ecran)
static void afficherMatrice(const vector<vector<int>>& matrice)
{
    int lignes = matrice.size();
    for (int y = 0; y < lignes; y++)
    {
        int colonnes = matrice[y].size();
        for (int x = 0; x < colonnes; x++)
        {
            if (matrice[y][x] == 1)
            {
                cout << "\u2588\u2588"; // cellule vivante (carre plein)
            }
            else
            {
                cout << "\u2591\u2591"; // cellule morte (carre vide)
            }
        }
        cout << endl; // retour a la ligne a la fin de chaque rangee
    }
}

// _____________________| MOTEUR DE TEST D'UNE GRILLE |_____________________

bool testerGrille(const vector<vector<int>>& depart, int nbIterations,
                  const vector<vector<int>>& attendue, bool torique)
{
    if (depart.empty() || depart[0].empty())
    {
        return false;   // grille de depart invalide
    }
    int hauteur = depart.size();      // nombre de lignes
    int largeur = depart[0].size();   // nombre de colonnes

    Grille grille(largeur, hauteur, depart);   // on cree la grille de depart
    grille.setTorique(torique);                // grille classique ou torique

    for (int i = 0; i < nbIterations; i++)
    {
        grille.evolution();                    // on joue nbIterations iterations
    }

    // On recupere la matrice obtenue apres les evolutions
    vector<vector<int>> obtenue = grille.getMatrice();

    // Affichage visuel de la grille avant et apres le test
    cout << endl << "Grille de depart :" << endl;
    afficherMatrice(depart);

    cout << "Grille obtenue (apres " << nbIterations << " iteration(s)) :" << endl;
    afficherMatrice(obtenue);

    return obtenue == attendue;    // on compare avec la grille attendue
}

// _____________________| AFFICHAGE DU RESULTAT |_____________________

static bool verifier(const string& nom, bool resultat)
{
    if (resultat) { cout << "[OK]    " << nom << endl; }
    else          { cout << "[ECHEC] " << nom << endl; }
    cout << "-------------------------------------" << endl;
    return resultat;
}

// _____________________| SUITE DE TESTS UNITAIRES |_____________________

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

    // Un clignotant colle au bord haut : sur une grille classique, rien ne depasse en haut
    vector<vector<int>> bord = {
        {0,1,1,1,0},
        {0,0,0,0,0},
        {0,0,0,0,0} };
    vector<vector<int>> bordClassique = {
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,0,0,0} };
    // Meme depart sur une grille torique : la ligne du bas est voisine de celle du haut
    vector<vector<int>> bordTorique = {
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0} };

    bool toutEstBon = true;
    if (!verifier("clignotant, 1 iteration", testerGrille(clignotant, 1, clignotant1))) toutEstBon = false;
    if (!verifier("clignotant, 2 iterations", testerGrille(clignotant, 2, clignotant))) toutEstBon = false;
    if (!verifier("clignotant, grille rectangulaire", testerGrille(rectangle, 1, rectangle1))) toutEstBon = false;
    if (!verifier("bloc, 10 iterations", testerGrille(bloc, 10, bloc))) toutEstBon = false;
    if (!verifier("planeur, 4 iterations", testerGrille(planeur, 4, planeur4))) toutEstBon = false;

    if (!verifier("bord, grille classique", testerGrille(bord, 1, bordClassique, false))) toutEstBon = false;
    if (!verifier("bord, grille torique", testerGrille(bord, 1, bordTorique, true))) toutEstBon = false;

    return toutEstBon;
}
