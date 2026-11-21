#pragma once

#include <SFML/Graphics.hpp>

#include "grille.h"

class Afficheur
{
private:
    static constexpr unsigned int tailleCellule = 20;
    sf::RenderWindow fenetre;
    bool fenetreInitialisee = false;

public:
    void afficher(const Grille& grille, int iteration);
};
