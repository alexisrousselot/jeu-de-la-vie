# Jeu de la Vie — C++17 & SFML 3.1

Implémentation orientée objet en **C++17** de l'automate cellulaire du **Jeu de la Vie** de John Conway, réalisée par **Groupe 3 cpiA2 INFO CESI NICE**.  
Le projet propose une grille **torique** configurable par fichier texte, une sauvegarde automatique à chaque génération, deux moteurs de rendu polymorphiques (**Console UTF-8** et **Interface graphique SFML 3.1**) avec édition interactive à la souris, ainsi qu'une suite de **tests unitaires** intégrée.

---

## Sommaire

1. [Règles de simulation](#1-règles-de-simulation)
2. [Fonctionnalités](#2-fonctionnalités)
3. [Arborescence du projet](#3-arborescence-du-projet)
4. [Architecture orientée objet](#4-architecture-orientée-objet)
5. [Format des fichiers de grille (.txt)](#5-format-des-fichiers-de-grille-txt)
6. [Prérequis, compilation et exécution](#6-prérequis-compilation-et-exécution)
7. [Guide d'utilisation](#7-guide-dutilisation)

---

## 1. Règles de simulation

La grille évolue de manière synchrone à chaque itération en fonction des **8 voisines** immédiates de chaque cellule :

- **Survie** : une cellule vivante ayant **2 ou 3** voisines vivantes reste en vie.
- **Naissance** : une cellule morte ayant exactement **3** voisines vivantes devient vivante.
- **Mort** : dans tous les autres cas (`< 2` : isolement, `> 3` : surpopulation), la cellule meurt ou reste morte.
- **Grille torique** : les bords opposés communiquent entre eux (le bord gauche rejoint le bord droit, et le haut rejoint le bas grâce au calcul modulo).

---

## 2. Fonctionnalités

- **Menu de démarrage sécurisé** avec validation des entrées clavier (`1`, `2` ou `3`) :
  - **Mode 1 — Console** : affichage fluide dans le terminal en blocs Unicode (`██` pour une cellule vivante, `░░` pour une cellule morte).
  - **Mode 2 — Graphique (SFML 3.1.0)** :
    - Fenêtre graphique adaptée automatiquement aux dimensions de la grille (`20 × 20` px par cellule).
    - **Phase d'édition interactive** avant le lancement : **clic gauche** pour placer ou retirer des cellules sur la grille chargée, puis touche **`Espace`** pour démarrer la simulation.
    - Numéro d'itération affiché en temps réel dans le titre de la fenêtre.
  - **Mode 3 — Tests unitaires** : exécution automatique de 5 vérifications sur les motifs de référence (*clignotant*, *grille rectangulaire*, *bloc stable*, *planeur*).
- **Lecture de grille initiale** depuis un fichier `.txt` (comme `jdv.txt`), avec redemande automatique si le nom saisi est introuvable.
- **Paramétrage dynamique** du nombre d'itérations et du délai (en millisecondes) entre deux générations.
- **Sauvegarde automatique** de chaque génération dans `sauvegarde/iteration_<n>.txt`, dans le même format que le fichier d'entrée (chaque sauvegarde peut donc être rechargée comme nouvelle grille de départ).
- **Portabilité Windows clé en main** : la bibliothèque **SFML 3.1.0** (en-têtes, `.dll.a` et `.dll`) est directement incluse dans `external/SFML/`. Aucun téléchargement supplémentaire de SFML n'est nécessaire après un `git clone`.

---

## 3. Arborescence du projet

```text
jeu-de-la-vie/
├── .vscode/
│   ├── c_cpp_properties.json   # Configuration IntelliSense C++17
│   ├── launch.json             # Configuration de lancement / débogage (GDB + PATH SFML)
│   └── tasks.json              # Tâche de compilation g++
├── external/
│   └── SFML/                   # SFML 3.1.0 embarquée (include/, lib/, bin/)
├── include/                    # Fichiers d'en-tête (.h)
│   ├── afficheur.h             # Interface abstraite d'affichage et d'édition
│   ├── cellule.h               # Classe Cellule
│   ├── console.h               # Classe Console (affichage terminal)
│   ├── fichier.h               # Classe Fichier (lecture .txt)
│   ├── grille.h                # Classe Grille (logique métier & topologie torique)
│   ├── GUI.h                   # Classe GUI (affichage & édition SFML)
│   ├── jeu.h                   # Classe Jeu (orchestration de la simulation)
│   ├── sauvegarde.h            # Classe Sauvegarde (écriture iteration_N.txt)
│   └── test.h                  # Déclarations des tests unitaires
├── src/                        # Fichiers d'implémentation (.cpp)
│   ├── cellule.cpp
│   ├── console.cpp
│   ├── fichier.cpp
│   ├── grille.cpp
│   ├── GUI.cpp
│   ├── jeu.cpp
│   ├── main.cpp                # Point d'entrée et menu utilisateur
│   ├── sauvegarde.cpp
│   └── test.cpp
├── flowchart.md                # Diagramme de classes UML (Mermaid)
├── jdv.txt                     # Exemple de grille initiale (20 × 30)
└── README.md
```

---

## 4. Architecture orientée objet

Le code est découpé en **4 couches** indépendantes (le diagramme UML complet est consultable dans [`flowchart.md`](./flowchart.md)) :

| Couche | Classes / Modules | Responsabilité |
| :--- | :--- | :--- |
| **Modèle** | `Cellule`, `Grille` | Stocke l'état des cellules, calcule les voisins toriques et applique les règles d'évolution sur une grille temporaire. |
| **Vue (Polymorphisme)** | `Afficheur`, `Console`, `GUI` | Définit un contrat commun (`afficher`, `editer`) manipulé via `std::unique_ptr<Afficheur>`, isolant `Jeu` du support d'affichage. |
| **Entrées / Sorties** | `Fichier`, `Sauvegarde` | Charge la matrice de départ (`std::ifstream`) et exporte chaque génération dans `sauvegarde/` (`std::ofstream` + `std::filesystem`). |
| **Contrôleur & Tests** | `Jeu`, `main.cpp`, `test` | Configure la session, coordonne le cycle *édition → évolution → affichage → sauvegarde* et valide le moteur via `lancerTests()`. |

---

## 5. Format des fichiers de grille (`.txt`)

Un fichier source (ex. `jdv.txt`) est un fichier texte composé :
1. Sur la **1ʳᵉ ligne** : `nombre_de_lignes nombre_de_colonnes`
2. Sur les **lignes suivantes** : la matrice d'états séparés par des espaces (`1` = cellule vivante, `0` = cellule morte).

**Exemple (clignotant dans une grille `5 × 5`) :**

```text
5 5
0 0 0 0 0
0 0 1 0 0
0 0 1 0 0
0 0 1 0 0
0 0 0 0 0
```

---

## 6. Prérequis, compilation et exécution

### Prérequis
- **Windows 64 bits**
- Compilateur **GCC / MinGW-w64 (`g++`)** compatible **C++17** (par exemple via [MSYS2](https://www.msys2.org/) dans `C:\msys64\ucrt64\bin`)
- **VS Code** (recommandé, avec l'extension *C/C++*)

### Option A — Depuis VS Code (recommandé)
1. Ouvrir le dossier `jeu-de-la-vie` dans VS Code.
2. Aller dans l'onglet **Exécuter et déboguer** (`Ctrl + Shift + D`).
3. Vérifier que la configuration **« Lancer le jeu »** est sélectionnée en haut à gauche.
4. Appuyer sur **`F5`** : le projet est compilé automatiquement puis lancé dans une console externe avec le `PATH` SFML déjà configuré.

### Option B — En ligne de commande (PowerShell)
Depuis la racine du projet :

```powershell
# 1. Ajouter g++ (si MSYS2 n'est pas déjà dans le PATH) et les DLL SFML embarquées
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH;$PWD\external\SFML\bin"

# 2. Compiler tous les fichiers sources en C++17
g++ -g -std=c++17 -Iinclude -Iexternal/SFML/include `
    src/main.cpp src/cellule.cpp src/grille.cpp src/jeu.cpp `
    src/fichier.cpp src/sauvegarde.cpp src/GUI.cpp src/console.cpp src/test.cpp `
    -Lexternal/SFML/lib -lsfml-graphics -lsfml-window -lsfml-system `
    -o jeu_de_la_vie.exe

# 3. Lancer l'exécutable
.\jeu_de_la_vie.exe
```

---

## 7. Guide d'utilisation

Au lancement du programme, choisissez le mode souhaité :

```text
_________| mode de jeu |______ :
1 > mode console
2 > mode graphique
3 > mode test unitaire
choisissez le mode de jeu :
```

- **En choisissant `1` (Console) ou `2` (Graphique)** :
  1. Entrez le chemin du fichier de départ (par exemple `jdv.txt`, ou une sauvegarde existante comme `sauvegarde/iteration_5.txt`).
  2. Entrez le **nombre d'itérations** à simuler (ex. `50`).
  3. Entrez le **délai en millisecondes** entre deux générations (ex. `150`).
  4. *(En mode Graphique uniquement)* : cliquez avec le **bouton gauche de la souris** sur la fenêtre pour ajouter ou supprimer des cellules, puis appuyez sur **`Espace`** pour démarrer l'évolution.
- **En choisissant `3` (Tests unitaires)** :
  - Les 5 tests automatiques s'exécutent immédiatement et affichent `[OK]` ou `[ECHEC]` pour chaque cas sans demander de fichier.

---

