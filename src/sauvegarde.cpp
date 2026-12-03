#include <iostream>
#include "sauvegarde.h"
#include <fstream>
#include <filesystem>

using namespace std;

// _____________________| CONSTRUCTEURS |_____________________

Sauvegarde::Sauvegarde():nom_dossier("sauvegarde")
{
    filesystem::create_directories(nom_dossier);
}

Sauvegarde::Sauvegarde(const string& dossier) : nom_dossier(dossier)
{
    filesystem::create_directories(nom_dossier);
}

// _____________________| SAUVEGARDE D'UNE ITERATION |_____________________

bool Sauvegarde::sauvegarder(int iteration, const vector<vector<int>>& matrice)
{
    // A. Créer le chemin du fichier (ex: "output/iteration_0.txt")
    //    en collant nom_dossier + "/iteration_" + to_string(iteration) + ".txt"
    string chemin = nom_dossier+"/iteration_"+to_string(iteration)+".txt";

    // B. Ouvrir le fichier en écriture
    ofstream flux(chemin);

    // C. Vérifier si l'ouverture a réussi (comme dans fichier.cpp)
    if (flux)
    {
        // D. Récupérer la taille de la matrice :
        int lignes = matrice.size();
        int colonnes = matrice.empty() ? 0 : matrice[0].size();

        // E. Écrire la 1ʳᵉ ligne avec les dimensions :
        flux << lignes << " " << colonnes << endl;

        // F. Faire une double boucle for (i < lignes, j < colonnes)
        for (int i = 0; i < lignes; ++i) {
            for (int j = 0; j < colonnes; ++j) {
                flux << matrice[i][j] << " ";
            }
            flux << endl;
        }

        flux.close();
        return true;
    }
    else
    {
        cerr << "Impossible de creer le fichier : " << chemin << endl;
        return false;
    }
}
