#pragma once

#include "afficheur.h"

// Heritage de la classe Afficheur
class AfficheurConsole final : public Afficheur
{
public:
    void editerPattern(Grille& grille) override;
    void afficher(const Grille& grille, int iteration) override;
};
