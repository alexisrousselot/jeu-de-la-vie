#pragma once
#include "grille.h"

class Afficheur
{
    public:
    virtual ~Afficheur()=default;
    virtual void afficher(const Grille& grille, int iteration) = 0;
    virtual void editer(Grille& grille) = 0;

};