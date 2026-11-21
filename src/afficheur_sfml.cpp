#include "afficheur_sfml.h"

#include <string>

using namespace std;

void AfficheurSFML::initialiserFenetre(const Grille& grille)
{
    if (fenetreInitialisee)
    {
        return;
    }

    const auto largeur = static_cast<unsigned int>(grille.getLargeur()) * tailleCellule;
    const auto hauteur = static_cast<unsigned int>(grille.getHauteur()) * tailleCellule;
    fenetre.create(sf::VideoMode({largeur, hauteur}), "Jeu de la Vie");
    fenetre.setFramerateLimit(60);
    fenetreInitialisee = true;
}

void AfficheurSFML::dessinerFenetre(const Grille& grille, const string& titre)
{
    if (!fenetre.isOpen())
    {
        return;
    }

    fenetre.clear(sf::Color(30, 30, 30));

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

    fenetre.setTitle(titre);
    fenetre.display();
}

void AfficheurSFML::editerPattern(Grille& grille)
{
    initialiserFenetre(grille);

    while (fenetre.isOpen())
    {
        bool demarrer = false;

        while (const std::optional event = fenetre.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                fenetre.close();
                return;
            }

            if (const auto* touche = event->getIf<sf::Event::KeyPressed>())
            {
                if (touche->code == sf::Keyboard::Key::Space)
                {
                    demarrer = true;
                    break;
                }
            }

            if (const auto* clic = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (clic->button == sf::Mouse::Button::Left
                    && clic->position.x >= 0 && clic->position.y >= 0)
                {
                    const int x = clic->position.x / static_cast<int>(tailleCellule);
                    const int y = clic->position.y / static_cast<int>(tailleCellule);
                    grille.basculerCellule(x, y);
                }
            }
        }

        if (demarrer)
        {
            return;
        }

        dessinerFenetre(grille, "Jeu de la Vie - edition du motif (Espace pour demarrer)");
    }
}

void AfficheurSFML::afficher(const Grille& grille, int iteration)
{
    initialiserFenetre(grille);

    if (fenetre.isOpen())
    {
        while (const std::optional event = fenetre.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                fenetre.close();
            }
        }
    }

    dessinerFenetre(grille, "Jeu de la Vie - iteration " + to_string(iteration));
}
