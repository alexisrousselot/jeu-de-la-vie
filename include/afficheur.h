#pragma once
#include "grille.h"

// _____________________| INTERFACE AFFICHEUR |_____________________

class Afficheur
{
    public:
    virtual ~Afficheur()=default;
    virtual void afficher(const Grille& grille, int iteration) = 0;
    virtual void editer(Grille& grille) = 0;

};
