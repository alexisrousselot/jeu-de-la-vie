#pragma once

#include <SFML/Graphics.hpp>

#include "afficheur.h"

// Heritage de la classe Afficheur
class AfficheurSFML : public Afficheur
{
private:
    static constexpr unsigned int tailleCellule = 20;
    sf::RenderWindow fenetre;
    bool fenetreInitialisee = false;

    void initialiserFenetre(const Grille& grille);
    void dessinerFenetre(const Grille& grille, const std::string& titre);

public:
    void editerPattern(Grille& grille) override;
    void afficher(const Grille& grille, int iteration) override;
};
