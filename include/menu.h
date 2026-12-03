#pragma once
#include "fichier.h"

// _____________________| CLASSE MENU |_____________________

class Menu
{
    private:
        int choisirMode();
        Fichier chargerFichier();
        int demanderIterations();
        int demanderDelai();

    public:
        Menu() = default;
        int lancer();
};
