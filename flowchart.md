# Diagramme de classes

```mermaid
classDiagram
    class Etat {
        <<abstract>>
        +estVivant() bool
        +inverser() unique_ptr~Etat~
        +cloner() unique_ptr~Etat~
    }

    class EtatVivant
    class EtatMort

    class Cellule {
        -unique_ptr~Etat~ etat
        +Cellule()
        +getCellule() bool
        +setCellule(bool vivante) void
        +inverser() void
    }

    class Regle {
        <<abstract>>
        +etatSuivant(bool vivante, int nbVoisins) bool
    }

    class RegleConway

    class Grille {
        -int LARGEUR
        -int HAUTEUR
        -vector~vector~Cellule~~ cellule
        -bool torique
        -shared_ptr~Regle~ regle
        -calcul_voisin(int x, int y) int
        +Grille(int largeur, int hauteur, vector~vector~int~~ matrice)
        +evolution() void
        +getMatrice() vector~vector~int~~
        +inverserCellule(int x, int y) void
        +setTorique(bool actif) void
        +setRegle(shared_ptr~Regle~ r) void
        +getLargeur() int
        +getHauteur() int
        +estVivante(int x, int y) bool
    }

    class Afficheur {
        <<interface>>
        +afficher(Grille grille, int iteration) void
        +editer(Grille grille) void
    }

    class Console
    class GUI {
        -bool fenetreCree
        -RenderWindow window
        -int tailleCellule
        +initialiserFenetre(Grille grille) void
        +dessinerFenetre(Grille grille, string titre) void
    }

    class Sauvegarde {
        -string nom_dossier
        +Sauvegarde(string nomFichierEntree)
        +sauvegarder(int iteration, vector~vector~int~~ matrice) bool
    }

    class Fichier {
        -string nomFichier
        -int lignes
        -int colonnes
        -vector~vector~int~~ matrice
        +lire() bool
        +getNom() string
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
        +Jeu(delai, nb_iterations, lignes, colonnes, matrice, afficheur, nomFichier, torique)
        +executer() void
    }

    class Menu {
        -string fichierInitial
        -choisirMode() int
        -chargerFichier() Fichier
        -demanderIterations() int
        -demanderDelai() int
        -demanderTorique() int
        +lancer() int
    }

    Etat <|-- EtatVivant
    Etat <|-- EtatMort
    Regle <|-- RegleConway
    Afficheur <|-- Console
    Afficheur <|-- GUI
    Cellule "1" *-- "1" Etat : possede
    Grille "1" *-- "0..*" Cellule : contient
    Grille "1" o-- "1" Regle : utilise
    Jeu "1" *-- "1" Grille : contient
    Jeu "1" *-- "1" Sauvegarde : contient
    Jeu "1" *-- "1" Afficheur : possede
    Afficheur ..> Grille : utilise
    Menu ..> Fichier : charge
    Menu ..> Jeu : cree
```
