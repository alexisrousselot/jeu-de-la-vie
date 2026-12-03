#include "cellule.h"//appel du plan de la classe definis dans .h

using namespace std;

// _____________________| CONSTRUCTEURS |_____________________

// constructeur : la cellule est morte au depart
Cellule :: Cellule() : etat(make_unique<EtatMort>()) {}

// constructeur de copie : on clone l'etat
Cellule :: Cellule(const Cellule& autre) : etat(autre.etat->cloner()) {}

// operateur d'affectation : meme principe
Cellule& Cellule :: operator=(const Cellule& autre)
{
    if (this != &autre)
    {
        etat = autre.etat->cloner();
    }
    return *this;
}

// _____________________| GETTER & SETTER |_____________________

//cellule :: montre que la fonction appartient a la classe cellule
// le polymorphisme joue ici : on ne sait pas si etat est vivant ou mort
bool Cellule :: getCellule() const { return etat->estVivant(); }

void Cellule :: setCellule(bool vivante)
{
    if (vivante) { etat = make_unique<EtatVivant>(); }
    else         { etat = make_unique<EtatMort>(); }
}

void Cellule :: inverser() { etat = etat->inverser(); }
