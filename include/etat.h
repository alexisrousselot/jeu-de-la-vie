#pragma once
#include <memory>

// _____________________| HIERARCHIE ETAT |_____________________

// Classe de base abstraite : un etat possible pour une cellule.
// Les classes filles (EtatVivant, EtatMort) redefinissent les methodes virtuelles.
class Etat
{
    public:
    virtual ~Etat() = default;

    virtual bool estVivant() const = 0;                  // vrai si l'etat est "vivant"
    virtual std::unique_ptr<Etat> inverser() const = 0;  // renvoie l'etat oppose
    virtual std::unique_ptr<Etat> cloner() const = 0;    // renvoie une copie de l'etat
};

// Etat d'une cellule vivante
class EtatVivant : public Etat
{
    public:
    bool estVivant() const override;
    std::unique_ptr<Etat> inverser() const override;
    std::unique_ptr<Etat> cloner() const override;
};

// Etat d'une cellule morte
class EtatMort : public Etat
{
    public:
    bool estVivant() const override;
    std::unique_ptr<Etat> inverser() const override;
    std::unique_ptr<Etat> cloner() const override;
};
