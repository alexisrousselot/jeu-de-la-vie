#include "etat.h"

using namespace std;

// _____________________| ETAT VIVANT |_____________________

bool EtatVivant :: estVivant() const { return true; }
unique_ptr<Etat> EtatVivant :: inverser() const { return make_unique<EtatMort>(); }
unique_ptr<Etat> EtatVivant :: cloner() const { return make_unique<EtatVivant>(); }

// _____________________| ETAT MORT |_____________________

bool EtatMort :: estVivant() const { return false; }
unique_ptr<Etat> EtatMort :: inverser() const { return make_unique<EtatVivant>(); }
unique_ptr<Etat> EtatMort :: cloner() const { return make_unique<EtatMort>(); }
