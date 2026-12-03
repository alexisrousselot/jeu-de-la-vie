#ifdef _WIN32
#include <windows.h>
#endif
#include "menu.h"

// _____________________| POINT D'ENTREE DU PROGRAMME |_____________________

// Utilisation : jeu_de_la_vie.exe [fichier_de_depart.txt]
// Le fichier passe en parametre est utilise pour la premiere partie (sinon le menu le demande).
int main(int argc, char* argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001); // configure pour utiliser l'encodage UTF-8 (accents + car speciaux)
#endif
    string fichier = (argc > 1) ? argv[1] : "";
    Menu menu(fichier);
    return menu.lancer();
}
