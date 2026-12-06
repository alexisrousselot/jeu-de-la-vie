# Jeu de la Vie (Conway's Game of Life) — Groupe 3 

Implémentation orientée objet en **C++17** de l'automate cellulaire *Jeu de la Vie* de John Conway, avec double interface d'affichage (**terminal** et **interface graphique SFML**), sauvegarde horodatée des générations et suite de tests unitaires intégrée.

---

## 1. Principe et règles implémentées

La grille évolue selon les règles classiques de Conway :

- **Survie** : une cellule vivante reste vivante si elle possède **2 ou 3** voisines vivantes.

- **Naissance** : une cellule morte devient vivante si elle possède exactement **3** voisines vivantes.

- **Mort** : dans tous les autres cas (isolement ou surpopulation), la cellule meurt ou reste morte.

### Spécificités 
- **Grille torique** : le voisinage (8 voisins) est calculé avec un modulo sur la largeur et la hauteur (`(x + i + LARGEUR) % LARGEUR`). Les bords gauche/droite et haut/bas communiquent sans effet de frontière.

- **Arrêt automatique sur état stable** : à chaque itération, le moteur compare l'état avant et après évolution (`avant == apres`). Si la grille n'évolue plus, la simulation s'arrête proprement avant d'atteindre la limite d'itérations.

---

## 2. Fonctionnalités

- **Menu interactif prenant en compte les erreurs** (`Menu`) : validation des entrées sur `cin` afin d'éviter les boucles infinies en cas de saisie invalide, puis retour automatique au menu à la fin de chaque action.
- **Chargement depuis fichier `.txt`** (`Fichier`) : lecture des dimensions et de la matrice initiale (ex. `jdv.txt`).
- **Sauvegarde automatique** (`Sauvegarde`) : exporte chaque génération au format texte dans un dossier horodaté `<nom>_out/AAAA-MM-JJ_HH-MM-SS/iteration_<n>.txt`.

### Utilisation et déroulement des modes

Au lancement, le programme affiche le menu principal avec 4 choix :

1. **`1` — Mode Console**
   - **Paramétrage** : saisie du nom du fichier source (ex. `jdv.txt`), du nombre d'itérations (`> 0`) et du délai entre deux générations en millisecondes (`>= 0`).
   - **Déroulement** : à chaque itération, le terminal est rafraîchi et affiche la grille en Unicode UTF-8 (caracteres speciaux) afin de rendre cela plus visuel que de simples 0 et 1 (`██` pour une cellule vivante, `░░` pour une cellule morte) suivie du numéro d'itération.
   - **Fin** : chaque génération est sauvegardée sur disque et rangee dans des dossiers orodatés; la simulation s'arrête à la limite demandée (ou plus tôt si la grille devient stable) puis revient au menu principal.

2. **`2` — Mode Graphique (SFML)**
   - **Paramétrage** : mêmes saisies initiales qu'en mode console (fichier source, nombre d'itérations, délai en ms).
   - **Phase d'édition interactive** : la fenêtre SFML s'ouvre sur la grille chargée (cellules vertes = vivantes, grises = mortes). Vous pouvez modifier le motif avant de lancer :
     - **Clic gauche** possibilité de cliquer sur une cellule pour inverser son état (vivante ↔ morte) --> permet d'ajouter des motifs avant la simulation;
     - **Touche `Espace`** pour démarrer la simulation ;
     - **Croix de la fenêtre** pour fermer l'affichage.
   - **Simulation** : la grille évolue au rythme du délai configuré, avec le numéro d'itération affiché dans le titre de la fenêtre et une sauvegarde automatique à chaque iteration dans un fichier txt rangé dans un dossier orodaté , avant de revenir au menu.

3. **`3` — Mode Tests unitaires**
   - **Déroulement** : exécute directement les 5 scénarios de vérification (aucun fichier ni paramètre à saisir), affiche les grilles de départ et d'arrivée ainsi que le résultat `[OK]` ou `[ECHEC]` en fonction du resulat de chaque comparaisons pour chaque cas.
   - **Fin** : appuyer sur `Entrée` pour revenir au menu principal.

4. **`0` — Quitter**
   - Ferme proprement le programme et retourne le code de sortie (`0` si tout est conforme).

---

## 3. Architecture orientée objet & Diagrammes UML

Le code est structuré en couches indépendantes afin de séparer la logique métier, les entrées/sorties et le rendu :

| Couche | Classes / Fichiers | Rôle |
| :--- | :--- | :--- |
| **Contrôleur** | `Menu`, `Jeu` | `Menu` gère l'interaction utilisateur et instancie la partie ; `Jeu` orchestre la boucle d'itération, l'affichage et la sauvegarde. |
| **Modèle** | `Grille`, `Cellule`, `Etat`, `EtatVivant`, `EtatMort` | `Grille` applique les règles de Conway sur une matrice 2D ; `Cellule` encapsule son état courant via un objet `Etat` polymorphe. |
| **Vue** | `Afficheur`, `Console`, `GUI` | `Afficheur` définit l'interface abstraite (`afficher`, `editer`) implémentée par `Console` et `GUI`. |
| **Entrées / Sorties** | `Fichier`, `Sauvegarde` | Lecture du fichier d'entrée et écriture des matrices générées à chaque itération. |
| **Tests** | `test.h`, `test.cpp` | Fonctions `testerGrille()` et `lancerTests()` validant 5 scénarios de référence. |

### Choix de conception clés
- **Polymorphisme de vue** : `Jeu` manipule un `std::unique_ptr<Afficheur>` sans dépendre du mode choisi (`Console` ou `GUI`).
- **État (*State Pattern*)** : l'état d'une `Cellule` est modélisé par les classes `EtatVivant` et `EtatMort` héritant de la classe abstraite `Etat` (`estVivant()`, `inverser()`, `cloner()`), avec copie dans `Cellule`.
- **Gestion mémoire RAII** : aucune allocation manuelle brute (`new`/`delete`) ; la durée de vie des états et de l'afficheur est garantie par `std::unique_ptr`.

### Documentation UML

#### Diagramme de classes ([source Mermaid](diagramme_classe.md))
![Diagramme de classes](docs/diagramme_classe.png)

#### Diagramme de séquence ([source Mermaid](diagramme_sequence.md))
![Diagramme de séquence](docs/diagramme_sequence.png)

#### Diagramme d'activité ([source Mermaid](diagramme_activite.md))
![Diagramme d'activité](docs/diagramme_activite.png)

---

## 4. Arborescence du dépôt

```text
jeu-de-la-vie/
├── .vscode/                 # Configuration build & debug VS Code (tasks.json, launch.json)
├── docs/                    # Diagrammes UML exportés en PNG
├── external/SFML/           # SFML 3.1.0 
├── include/                 # Fichiers d'en-tête (.h)
│   ├── afficheur.h          # Interface abstraite d'affichage et d'édition (Afficheur)
│   ├── cellule.h            # Classe Cellule encapsulant un std::unique_ptr<Etat>
│   ├── console.h            # Affichage terminal UTF-8 (Console, hérite de Afficheur)
│   ├── etat.h               # Hiérarchie du patron État (Etat, EtatVivant, EtatMort)
│   ├── fichier.h            # Lecture de la grille initiale depuis un .txt (Fichier)
│   ├── grille.h             # Grille torique 2D et règles de Conway (Grille)
│   ├── GUI.h                # Interface graphique SFML 3.1.0 (GUI, hérite de Afficheur)
│   ├── jeu.h                # Moteur de simulation (Jeu)
│   ├── menu.h               # Menu interactif et validation des saisies (Menu)
│   ├── sauvegarde.h         # Export horodaté des itérations (Sauvegarde)
│   └── test.h               # Déclarations de la suite de tests unitaires (testerGrille, lancerTests)
├── src/                     # Fichiers sources (.cpp)
│   ├── main.cpp             # Point d'entrée (encodage UTF-8 console + lancement du Menu)
│   ├── menu.cpp             # Implémentation du menu et orchestration des parties
│   ├── jeu.cpp              # Boucle d'évolution, détection d'état stable et temporisation
│   ├── grille.cpp           # Calcul torique des voisins, évolution et inversion de cellule
│   ├── cellule.cpp          # Copie profonde (cloner()) et changement d'état d'une cellule
│   ├── etat.cpp             # Comportements de EtatVivant et EtatMort
│   ├── console.cpp          # Rendu terminal ANSI / Unicode (██ / ░░)
│   ├── GUI.cpp              # Fenêtre SFML, édition au clic souris et rendu par itération
│   ├── fichier.cpp          # Lecture et parsing de la matrice depuis le disque
│   ├── sauvegarde.cpp       # Création des dossiers horodatés et écriture des iteration_<n>.txt
│   └── test.cpp             # Implémentation des 5 tests unitaires
├── diagramme_activite.md    # Diagramme d'activité UML
├── diagramme_classe.md      # Diagramme de classes UML
├── diagramme_sequence.md    # Diagramme de séquence UML
├── jdv.txt                  # Exemple de grille initiale (20 lignes x 30 colonnes)
├── lancer_jeu.bat           # Lanceur autonome hors VS Code (double-clic)
└── README.md
```

---

## 5. Format du fichier d'entrée

Le fichier texte source contient les dimensions `lignes colonnes` sur la première ligne, suivies de la matrice de `0` (morte) et de `1` (vivante) séparés par des espaces :

```text
5 5
0 0 0 0 0
0 0 1 0 0
0 0 1 0 0
0 0 1 0 0
0 0 0 0 0
```

Un exemple prêt à l'emploi (`20 30`) est fourni dans [jdv.txt](jdv.txt).

---

## 6. Compilation et exécution (Windows)

### Prérequis
- Compilateur **`g++` (MSYS2 UCRT64)** supportant **C++17**.
- **Aucune installation externe de SFML n'est nécessaire** : la bibliothèque **SFML 3.1.0** (en-têtes, bibliothèques d'édition de liens et DLL) est déjà incluse dans `external/SFML/`.

### Option A — Lancement direct hors VS Code
Double-cliquez simplement sur **`lancer_jeu.bat`** à la racine du dépôt : le script configure le `PATH` vers les DLL SFML embarquées (compile `jeu_de_la_vie.exe` si absent) puis lance le jeu dans un terminal Windows UTF-8.

### Option B — Via VS Code
- **`Ctrl + Shift + B`** : compile l'ensemble du projet dans `jeu_de_la_vie.exe`.
- **`F5`** : compile et lance le programme dans le terminal configuré avec les DLL SFML.

### Option C — En ligne de commande (PowerShell)

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH;$PWD\external\SFML\bin"

g++ -Wall -Wextra -g -std=c++17 -Iinclude -Iexternal/SFML/include `
    src/main.cpp src/Menu.cpp src/cellule.cpp src/etat.cpp src/grille.cpp `
    src/jeu.cpp src/fichier.cpp src/sauvegarde.cpp src/GUI.cpp src/console.cpp src/test.cpp `
    -Lexternal/SFML/lib -lsfml-graphics -lsfml-window -lsfml-system `
    -o jeu_de_la_vie.exe

.\jeu_de_la_vie.exe
```

---

## 7. Tests unitaires

Pour vérifier l'intégrité du moteur de simulation, lancer l'exécutable et choisir l'option **`3 > mode test unitaire`**.  
La suite exécute automatiquement 5 vérifications avec affichage avant/après dans la console :

1. **Clignotant (1 itération)** : passage d'une barre verticale à horizontale (oscillateur de période 2).
2. **Clignotant (2 itérations)** : retour exact à la configuration initiale.
3. **Grille rectangulaire (5 × 7)** : vérification de l'indépendance entre largeur et hauteur.
4. **Bloc (10 itérations)** : validation d'une structure stable (2 × 2).
5. **Planeur (*Glider*, 4 itérations)** : vérification du déplacement diagonal d'une case après 4 générations.
