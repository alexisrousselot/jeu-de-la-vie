#include <iostream>
#include "sauvegarde.h"
#include <fstream>
#include <filesystem>
#include <ctime>

using namespace std;

// _____________________| CONSTRUCTEURS |_____________________

Sauvegarde::Sauvegarde():nom_dossier("sauvegarde")
{
    filesystem::create_directories(nom_dossier);
}

// nomFichierEntree : fichier de depart (ex: "jdv.txt")
// le dossier cree est : jdv_out/AAAA-MM-JJ_HH-MM-SS  (un nouveau dossier a chaque execution)
Sauvegarde::Sauvegarde(const string& nomFichierEntree)
{
    // nom du fichier sans dossier ni extension : "data/jdv.txt" -> "jdv"
    string nomBase = filesystem::path(nomFichierEntree).stem().string();

    // date et heure de l'execution
    time_t maintenant = time(nullptr);
    char horodatage[32];
    strftime(horodatage, sizeof(horodatage), "%Y-%m-%d_%H-%M-%S", localtime(&maintenant));

    nom_dossier = nomBase + "_out/" + horodatage;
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
