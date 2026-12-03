#pragma once // eviter les inclusion multiples
#include <memory>
#include "etat.h"

// _____________________| CLASSE CELLULE |_____________________

// Une cellule possede un etat (vivant ou mort) manipule par polymorphisme.
class Cellule
{
    private:
    std::unique_ptr<Etat> etat;   // pointeur vers l'etat courant

    public:
    Cellule();                              // une cellule est morte au depart
    Cellule(const Cellule& autre);          // copie profonde (clone de l'etat)
    Cellule& operator=(const Cellule& autre);
    Cellule(Cellule&&) = default;
    Cellule& operator=(Cellule&&) = default;

    bool getCellule() const;                // vrai si la cellule est vivante
    void setCellule(bool vivante);          // change l'etat (true = vivant)
    void inverser();                        // vivant <-> mort
};
