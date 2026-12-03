#include <windows.h>
#include "Menu.h"

// _____________________| POINT D'ENTREE DU PROGRAMME |_____________________

int main()
{
    SetConsoleOutputCP(65001); // configure pour utiliser l'encodage UTF-8 (accents + car speciaux)
    Menu menu;
    return menu.lancer();
}
