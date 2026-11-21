//utilisation des fonctions de la classe Cellule

#include "cellule.h"//appel du plan de la classe definis dans .h

bool Cellule :: getCellule() const //implementation du getter
{
    return Vivant;
}
//cellulle :: montre que la fonction appartient à la classe cellule
void Cellule :: setCellule(bool state)//implementation du setter
{
    Vivant=state;//ecrase la valeur precedement definie dans private
}

//constructeur (initialisation de la celule a morte)
Cellule :: Cellule(bool etat ) : Vivant(etat){}