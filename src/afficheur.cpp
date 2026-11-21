#include "afficheur.h"

#include <iostream>
#include <string>

using namespace std;

void Afficheur::afficher(const Grille& grille, int iteration)
{
    cout << "\033[H\033[J" << flush;

    for (int y = 0; y < grille.getHauteur(); ++y)
    {
        for (int x = 0; x < grille.getLargeur(); ++x)
        {
            if (grille.estVivante(x, y))
            {
                cout << "\u2588\u2588";
            }
            else
            {
                cout << "\u2591\u2591";
            }
        }
        cout << endl;
    }

    cout << endl;

    if (!fenetreInitialisee)
    {
        const auto largeur = static_cast<unsigned int>(grille.getLargeur()) * tailleCellule;
        const auto hauteur = static_cast<unsigned int>(grille.getHauteur()) * tailleCellule;
        fenetre.create(sf::VideoMode({largeur, hauteur}), "Jeu de la Vie");
        fenetre.setFramerateLimit(60);
        fenetreInitialisee = true;
    }

    if (!fenetre.isOpen())
    {
        return;
    }

    while (const std::optional event = fenetre.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            fenetre.close();
        }
    }

    if (!fenetre.isOpen())
    {
        return;
    }

    fenetre.clear(sf::Color(30, 30, 30));

    const string iterationTexte = to_string(iteration);
    sf::RectangleShape cellule(sf::Vector2f(
        static_cast<float>(tailleCellule - 1),
        static_cast<float>(tailleCellule - 1)));

    for (int y = 0; y < grille.getHauteur(); ++y)
    {
        for (int x = 0; x < grille.getLargeur(); ++x)
        {
            cellule.setPosition(sf::Vector2f(
                static_cast<float>(x * tailleCellule),
                static_cast<float>(y * tailleCellule)));
            cellule.setFillColor(grille.estVivante(x, y)
                                     ? sf::Color(80, 210, 120)
                                     : sf::Color(55, 55, 55));
            fenetre.draw(cellule);
        }
    }

    fenetre.setTitle("Jeu de la Vie - iteration " + iterationTexte);
    fenetre.display();
}
