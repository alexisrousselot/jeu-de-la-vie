#include "regle.h"

// _____________________| REGLE DE CONWAY |_____________________

bool RegleConway :: etatSuivant(bool vivante, int nbVoisins) const
{
    if (vivante)
    {
        return nbVoisins == 2 || nbVoisins == 3; //reste vivante ou meurt
    }
    return nbVoisins == 3; //naissance ou reste morte
}
