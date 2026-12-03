#pragma once
#include <string>
#include "fichier.h"

// _____________________| CLASSE MENU |_____________________

class Menu
{
    private:
        string fichierInitial;      // fichier donne en parametre du programme (peut etre vide)

        int choisirMode();
        Fichier chargerFichier();
        int demanderIterations();
        int demanderDelai();
        int demanderTorique();

    public:
        // fichierInitial : chemin passe en argument au lancement du programme ("" si aucun)
        Menu(const string& fichierInitial = "");
        int lancer();
};
