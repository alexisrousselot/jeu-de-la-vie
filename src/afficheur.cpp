#include "afficheur.h"

#include <iostream>
#include <string>

using namespace std;

void Afficheur::initialiserFenetre(const Grille& grille)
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

void Afficheur::afficherConsole(const Grille& grille) const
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
}

void Afficheur::dessinerFenetre(const Grille& grille, const string& titre)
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

void Afficheur::editerPattern(Grille& grille)
{
    initialiserFenetre(grille);
    afficherConsole(grille);
    cout << "Clic gauche: basculer une cellule. Espace: demarrer la simulation." << endl;

    while (fenetre.isOpen())
    {
        bool grilleModifiee = false;
        bool demarrer = false;

        while (const std::optional event = fenetre.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                fenetre.close();
                demarrer = true;
                break;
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
                if (clic->button == sf::Mouse::Button::Left)
                {
                    if (clic->position.x >= 0 && clic->position.y >= 0)
                    {
                        const int x = clic->position.x / static_cast<int>(tailleCellule);
                        const int y = clic->position.y / static_cast<int>(tailleCellule);
                        grille.basculerCellule(x, y);
                        grilleModifiee = true;
                    }
                }
            }
        }

        if (demarrer)
        {
            return;
        }

        if (grilleModifiee)
        {
            afficherConsole(grille);
            cout << "Clic gauche: basculer une cellule. Espace: demarrer la simulation." << endl;
        }

        dessinerFenetre(grille, "Jeu de la Vie - edition du motif (Espace pour demarrer)");
    }
}

void Afficheur::afficher(const Grille& grille, int iteration)
{
    afficherConsole(grille);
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
