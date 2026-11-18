# Diagramme de classes

```mermaid
classDiagram
    class Cellule {
        -bool Vivant
        +Cellule()
        +getCellule() bool
        +setCellule(state : bool) void
    }

    class Grille {
        -int LARGEUR
        -int HAUTEUR
        -vector<vector<Cellule>> cellule
        -calcul_voisin(x : int, y : int) int
        +Grille()
        +Grille(l : int, h : int)
        +afficher() void
        +motif() void
        +evolution() void
    }

    class Jeu {
        -int delai
        -Grille grille
        +Jeu(d : int, l : int, h : int)
        +executer() void
    }

    class Fichier {
        -string nomFichier
        -int lignes
        -int colonnes
        -vector<vector<int>> matrice
        +Fichier(nom : string)
        +lire() bool
        +getLignes() int
        +getColonnes() int
        +getMatrice() vector<vector<int>>
    }

    Grille "1" *-- "0..*" Cellule : contient
    Jeu "1" *-- "1" Grille : contient
```
