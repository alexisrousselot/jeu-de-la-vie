#pragma once

#include "grille.h"

// CLass abstraite
class Afficheur
{
public:
    virtual ~Afficheur() = default;

    virtual void editerPattern(Grille& grille) = 0;
    virtual void afficher(const Grille& grille, int iteration) = 0;
};
