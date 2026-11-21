#pragma once

#include <SFML/Graphics.hpp>
#include <string>

#include "grille.h"

class Afficheur
{
private:
    static constexpr unsigned int tailleCellule = 20;
    sf::RenderWindow fenetre;
    bool fenetreInitialisee = false;

    void initialiserFenetre(const Grille& grille);
    void afficherConsole(const Grille& grille) const;
    void dessinerFenetre(const Grille& grille, const std::string& titre);

public:
    void editerPattern(Grille& grille);
    void afficher(const Grille& grille, int iteration);
};
