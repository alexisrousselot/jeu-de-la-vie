# Diagramme de classes

```mermaid
classDiagram
    class Cellule {
        -bool Vivant
        +Cellule()
        +getCellule() bool
        +setCellule(bool state) void
    }

    class Grille {
        -int LARGEUR
        -int HAUTEUR
        -vector~vector~Cellule~~ cellule
        -calcul_voisin(int x, int y) int
        +Grille()
        +Grille(int l, int h)
        +Grille(int largeur, int hauteur, vector~vector~int~~ matrice)
        +motif() void
        +evolution() void
        +getMatrice() vector~vector~int~~
        +inverserCellule(int x, int y) void
        +getLargeur() int
        +getHauteur() int
        +estVivante(int x, int y) bool
    }

    class Afficheur {
        <<interface>>
        +afficher(Grille grille, int iteration) void
        +editer(Grille grille) void
    }

    class Console {
        +afficher(Grille grille, int iteration) void
        +editer(Grille grille) void
    }

    class GUI {
        -int largeur
        -int hauteur
        -bool fenetreCree
        -RenderWindow window
        -int tailleCellule
        +GUI()
        +initialiserFenetre(Grille grille) void
        +dessinerFenetre(Grille grille, string titre) void
        +afficher(Grille grille, int iterations) void
        +gererEvenements() bool
        +editer(Grille grille) void
    }

    class Sauvegarde {
        -string nom_dossier
        +Sauvegarde()
        +Sauvegarde(string dossier)
        +sauvegarder(int iteration, vector~vector~int~~ matrice) bool
    }

    class Fichier {
        -string nomFichier
        -int lignes
        -int colonnes
        -vector~vector~int~~ matrice
        +Fichier(string nom)
        +lire() bool
        +getLignes() int
        +getColonnes() int
        +getMatrice() vector~vector~int~~
    }

    class Jeu {
        -int delai
        -int nb_iteration
        -Grille grille
        -Sauvegarde sauvegarde
        -unique_ptr~Afficheur~ ptrAfficheur
        +Jeu(int d, int i, int l, int h)
        +Jeu(int delai, int nb_iterations, int lignes, int colonnes, vector~vector~int~~ matrice, unique_ptr~Afficheur~ afficheur)
        +executer() void
    }

    Jeu "1" *-- "1" Grille : contient
    Jeu "1" *-- "1" Sauvegarde : contient
    Jeu "1" *-- "1" Afficheur : possède (unique_ptr)
    Grille "1" *-- "0..*" Cellule : contient
    Afficheur <|-- Console : hérite
    Afficheur <|-- GUI : hérite
    Afficheur ..> Grille : utilise

    style Jeu stroke:#8B5CF6,stroke-width:3px
    style Grille stroke:#3B82F6,stroke-width:3px
    style Cellule stroke:#3B82F6,stroke-width:3px
    style Afficheur stroke:#10B981,stroke-width:3px
    style Console stroke:#10B981,stroke-width:3px
    style GUI stroke:#10B981,stroke-width:3px
    style Fichier stroke:#F59E0B,stroke-width:3px
    style Sauvegarde stroke:#F59E0B,stroke-width:3px
```
