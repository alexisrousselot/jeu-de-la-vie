#include "cellule.h"

bool Cellule :: getCellule()
{
    return Vivant;
}

void Cellule :: setCellule(bool state)
{
    Vivant=state;
}

    //constructeur
    Cellule :: Cellule(){Vivant=false;}

