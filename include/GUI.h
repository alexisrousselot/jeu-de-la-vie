#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "grille.h"
#include "afficheur.h"

// _____________________| CLASSE GUI |_____________________

class GUI : public Afficheur
{
    private:
    int largeur;
    int hauteur;
    bool fenetreCree = false;
    sf::RenderWindow window;
    const int tailleCellule = 20;

    public:
    GUI() = default; //constructeur
    void initialiserFenetre(const Grille& Grille);
    void dessinerFenetre(const Grille& Grille,const string& titre);
    void afficher(const Grille& grille, int iterations) override;
    bool gererEvenements();//verifie si la fenetre est ouverte et permet de fermer la fenetre si on clique sur la croix
    void editer(Grille& grille) override;
    
    
};
