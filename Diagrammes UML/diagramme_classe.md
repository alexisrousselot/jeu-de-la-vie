# Diagramme de classes — Jeu de la Vie

```mermaid
classDiagram
 
    class Menu {
        -choisirMode() int
        -chargerFichier() Fichier
        -demanderIterations() int
        -demanderDelai() int
        +Menu()
        +lancer() int
    }
 
    class Jeu {
        -int delai
        -int nb_iteration
        -Grille grille
        -Sauvegarde sauvegarde
        -unique_ptr~Afficheur~ ptrAfficheur
        +Jeu(int delai, int nb_iterations, int lignes, int colonnes, vector~vector~int~~ matrice, unique_ptr~Afficheur~ afficheur, string nomFichier)
        +executer() void
    }
 
    class Grille {
        -int LARGEUR
        -int HAUTEUR
        -vector~vector~Cellule~~ cellule
        -calcul_voisin(int x, int y) int
        +Grille(int largeur, int hauteur, vector~vector~int~~ matrice)
        +evolution() void
        +getMatrice() vector~vector~int~~
        +inverserCellule(int x, int y) void
        +getLargeur() int
        +getHauteur() int
        +estVivante(int x, int y) bool
    }
 
    class Cellule {
        -unique_ptr~Etat~ etat
        +Cellule()
        +Cellule(Cellule autre)
        +getCellule() bool
        +setCellule(bool vivante) void
        +inverser() void
    }
 
    class Etat {
        <<abstract>>
        +~Etat()
        +estVivant()* bool
        +inverser()* unique_ptr~Etat~
        +cloner()* unique_ptr~Etat~
    }
 
    class EtatVivant {
        +estVivant() bool
        +inverser() unique_ptr~Etat~
        +cloner() unique_ptr~Etat~
    }
 
    class EtatMort {
        +estVivant() bool
        +inverser() unique_ptr~Etat~
        +cloner() unique_ptr~Etat~
    }
 
    class Afficheur {
        <<interface>>
        +~Afficheur()
        +afficher(Grille grille, int iteration)* void
        +editer(Grille grille)* void
    }
 
    class Console {
        +afficher(Grille grille, int iteration) void
        +editer(Grille grille) void
    }
 
    class GUI {
        -bool fenetreCree
        -RenderWindow window
        -int tailleCellule
        +GUI()
        +initialiserFenetre(Grille grille) void
        +dessinerFenetre(Grille grille, string titre) void
        +afficher(Grille grille, int iterations) void
        +editer(Grille grille) void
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
        +getNomFichier() string
    }
 
    class Sauvegarde {
        -string nom_dossier
        +Sauvegarde(string nomFichierEntree)
        +sauvegarder(int iteration, vector~vector~int~~ matrice) bool
    }
 
    Menu ..> Fichier : crée et lit
    Menu ..> Jeu : instancie
    Menu ..> Console : instancie
    Menu ..> GUI : instancie
 
    Jeu "1" *-- "1" Grille : contient
    Jeu "1" *-- "1" Sauvegarde : contient
    Jeu "1" *-- "1" Afficheur : possède
 
    Grille "1" *-- "0..*" Cellule : contient
    Cellule "1" *-- "1" Etat : possède
 
    Etat <|-- EtatVivant : hérite
    Etat <|-- EtatMort : hérite
 
    Afficheur <|.. Console : implémente
    Afficheur <|.. GUI : implémente
    Afficheur ..> Grille : affiche / édite
```
