# Diagramme de séquence — Jeu de la Vie

```mermaid
sequenceDiagram
    actor Utilisateur
    participant Menu
    participant Fichier
    participant Jeu
    participant Afficheur as Afficheur (Console / GUI)
    participant Grille
    participant Sauvegarde

    Utilisateur->>Menu: Lancer le programme
    Menu->>Utilisateur: Choisir mode, fichier, itérations, délai
    Utilisateur-->>Menu: Saisie des paramètres

    Menu->>Fichier: lire()
    Fichier-->>Menu: matrice, lignes, colonnes

    Menu->>Afficheur: Créer (Console ou GUI)
    Menu->>Jeu: Créer Jeu(paramètres, afficheur)
    Menu->>Jeu: executer()

    Jeu->>Afficheur: editer(grille)
    opt Mode GUI uniquement
        Utilisateur->>Afficheur: Clic souris sur une cellule
        Afficheur->>Grille: inverserCellule(x, y)
        Utilisateur->>Afficheur: Touche Espace (démarrer)
    end

    loop tant que iteration < nb_iteration
        Jeu->>Grille: getMatrice() (état avant)
        Jeu->>Grille: evolution()
        Jeu->>Grille: getMatrice() (état après)
        Jeu->>Afficheur: afficher(grille, iteration)
        Jeu->>Sauvegarde: sauvegarder(iteration, apres)

        opt avant == apres (grille stable)
            Note over Jeu: Arrêt anticipé de la boucle
        end
    end

    Jeu-->>Menu: Fin de la partie (retour au menu)
```
