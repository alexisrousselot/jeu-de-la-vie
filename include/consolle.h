#pragma once
#include "grille.h"
#include "afficheur.h"

class Consolle : public Afficheur
{
    public:
    void afficher(const Grille& grille, int iteration) override;
    void editer(Grille& grille) override;
};
