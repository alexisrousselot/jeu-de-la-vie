#pragma once
#include "grille.h"
#include "afficheur.h"

// _____________________| CLASSE CONSOLE |_____________________

class Console : public Afficheur
{
    public:
    void afficher(const Grille& grille, int iteration) override;
    void editer(Grille& grille) override;
};
