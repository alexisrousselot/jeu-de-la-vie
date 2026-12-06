# Diagramme d'activité — Jeu de la Vie

```mermaid
flowchart TD
    Start((Début)) --> Menu("Afficher le menu (Menu::lancer)")
    Menu --> Choix{"Mode choisi ?"}

    Choix -->|"0 : Quitter"| End((Fin))
    Choix -->|"3 : Tests"| Tests("Exécuter les 5 tests unitaires (lancerTests)")
    Tests --> Menu

    Choix -->|"1 : Console / 2 : GUI"| Fichier("Saisir et lire le fichier source (Fichier::lire)")
    Fichier --> Valide{"Fichier valide ?"}
    Valide -->|"Non"| Fichier
    Valide -->|"Oui"| Params("Saisir nb_iterations et delai")

    Params --> Init("Créer Afficheur (Console/GUI) et Jeu")
    Init --> EstGUI{"Mode GUI ?"}
    EstGUI -->|"Oui"| Edit("Éditer la grille à la souris (Espace pour démarrer)")
    Edit --> Boucle{"iteration < nb_iteration ?"}
    EstGUI -->|"Non"| Boucle

    Boucle -->|"Non"| Menu
    Boucle -->|"Oui"| Evol("Faire évoluer la grille (Grille::evolution)")
    Evol --> AffSauv("Afficher la grille et sauvegarder l'itération")
    AffSauv --> Stable{"Grille stable (avant == apres) ?"}

    Stable -->|"Oui"| Arret("Afficher message d'arrêt anticipé")
    Arret --> Menu
    Stable -->|"Non"| Attente("Attendre delai ms puis iteration++")
    Attente --> Boucle

    style Start stroke:#10B981,stroke-width:3px
    style End stroke:#EF4444,stroke-width:3px
    style Choix stroke:#F59E0B,stroke-width:2px
    style Valide stroke:#F59E0B,stroke-width:2px
    style EstGUI stroke:#F59E0B,stroke-width:2px
    style Boucle stroke:#F59E0B,stroke-width:2px
    style Stable stroke:#F59E0B,stroke-width:2px
```
