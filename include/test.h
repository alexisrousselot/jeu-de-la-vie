#pragma once
#include <vector>

// _____________________| TESTS UNITAIRES |_____________________

// Joue nbIterations a partir de la grille de depart et compare avec la grille attendue.
// Les grilles sont des matrices de 0 et de 1 : matrice[ligne][colonne].
// Retourne true si la grille obtenue est celle attendue.
bool testerGrille(const std::vector<std::vector<int>>& depart, int nbIterations,
                  const std::vector<std::vector<int>>& attendue);

// Lance tous les tests et affiche [OK] ou [ECHEC] pour chacun.
// Retourne true si tous les tests passent.
bool lancerTests();
