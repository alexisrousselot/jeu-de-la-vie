#pragma once

// _____________________| HIERARCHIE REGLE |_____________________

// Classe de base abstraite : une regle de calcul de l'etat suivant d'une cellule.
// Pour changer les regles du jeu, il suffit d'ajouter une classe fille.
class Regle
{
    public:
    virtual ~Regle() = default;

    // renvoie vrai si la cellule sera vivante a l'iteration suivante
    // vivante : etat actuel de la cellule / nbVoisins : nombre de voisines vivantes
    virtual bool etatSuivant(bool vivante, int nbVoisins) const = 0;
};

// Regles classiques de Conway :
//  - une cellule morte avec exactement 3 voisines vivantes devient vivante
//  - une cellule vivante avec 2 ou 3 voisines vivantes reste vivante, sinon elle meurt
class RegleConway : public Regle
{
    public:
    bool etatSuivant(bool vivante, int nbVoisins) const override;
};
