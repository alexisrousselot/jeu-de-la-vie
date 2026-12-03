#include "GUI.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <optional>
#include "grille.h"

// _____________________| INITIALISATION DE LA FENETRE |_____________________

void GUI :: initialiserFenetre(const Grille& grille)
{
   if(!fenetreCree)
        {
        const int Largeur = grille.getLargeur()*tailleCellule;
        const int Hauteur = grille.getHauteur()*tailleCellule;
        window.create(sf::VideoMode({static_cast<unsigned int>(Largeur), 
                                     static_cast<unsigned int>(Hauteur)}), "Jeu de la vie"); 
        fenetreCree = true;  
        }
}

// _____________________| RENDU GRAPHIQUE |_____________________

void GUI :: dessinerFenetre(const Grille& grille,const string& titre)
{
    window.clear();
       
    sf::RectangleShape cellule(sf::Vector2f(tailleCellule - 1.0f, tailleCellule - 1.0f));
        
    for (int x = 0; x < grille.getLargeur(); ++x) 
        {
            for (int y = 0; y < grille.getHauteur(); ++y) 
            {
                cellule.setPosition({static_cast<float>(x * tailleCellule), 
                                        static_cast<float>(y * tailleCellule)});
                if (grille.estVivante(x, y))
                    
                    cellule.setFillColor(sf::Color(80,210,120));
                else 
                    cellule.setFillColor(sf::Color(55,55,55));                   
                    
                    
                window.draw(cellule);
            }
        }

    window.setTitle(titre);
    window.display();
}

// _____________________| MODE EDITION (CLIC SOURIS) |_____________________

void GUI :: editer(Grille& grille) //gere les interactions utilisateur 
{

    initialiserFenetre(grille);

        while (window.isOpen())
        {
            bool demarrer = false;

            while (const std::optional event = window.pollEvent())
            {
                if (event->is<sf::Event::Closed>())
                {
                    window.close();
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
                        grille.inverserCellule(x, y);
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

// _____________________| AFFICHAGE PAR ITERATION |_____________________

void GUI :: afficher(const Grille& grille, int iterations) // creation de la fenetre et affichage de la grille
{
        int x, y;
        initialiserFenetre(grille);

        if (!window.isOpen()) //verifie si la fenetre est ouverte
            return;
         
        while (const std::optional event = window.pollEvent()) 
        {
            if (event->is<sf::Event::Closed>())
                window.close();
   
        }

        dessinerFenetre(grille, "jeu de la vie - iteration # " + to_string(iterations));
     
    
}
