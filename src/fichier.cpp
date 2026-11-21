#include "fichier.h"
#include <fstream>
#include <iostream>
#include <sstream>
using namespace std;


bool Fichier::chargerGrille(const string& nomFichier,
                            int& largeurOut, int& hauteurOut,
                            vector<vector<bool>>& donneesOut)
{
    int hauteur=0, largeur=0;
    int i = 0;
    string ligne; // ligne de donnee lue du fichier
    
    ifstream fichier(nomFichier);
    
    if (fichier.is_open() == false) // verifie l'ouverture du fichier
    {
        cerr << "Erreur: Impossible d'ouvrier le fichier "<<nomFichier<< endl;
        return false;
    }//if fichier isopen

    if (!(fichier >> hauteur >> largeur))
    {
        cerr << "Erreur: Dimensions lues invalides" << endl ;
        return false;
    }

    getline(fichier,ligne); // pour passer le reste de la ligne des dimensions

   
    // Mise a jour des references des largeur et hauteur
    largeurOut = largeur;
    hauteurOut = hauteur;

    if (largeurOut <= 0 || hauteurOut <= 0)
    {
        cerr << "Erreur: Dimensions de grille invalides." << endl;
        return false;
    }

    donneesOut.assign(hauteurOut, vector<bool>(largeurOut,false)); // configure l*h et init a false le vector donneesOut

    while ( getline(fichier,ligne) && (i < hauteurOut)) // tant que getline true et que i est inferieur a hauteur
    {
        if (ligne.empty()==true) //si ligne vide
        {
            continue;
        }//if ligne empty

        if (hauteurOut <= 0 || largeurOut <= 0)
        {
            cerr << "Erreur: Dimensions de grille invalides." << endl;
            return false;
        }

        istringstream flux(ligne); // evite de prendre en compte les espace entre les char 0 1 0 1 => 0101
        for(int j=0; j<largeurOut; j++)
        {
            int valeur = 0;
            if (!(flux >> valeur))
            {
                break;
            }
            donneesOut[i][j]=(valeur == 1);
        }//for parcours ligne fichier
         i++; // incremente la hauteur (boucle while)
    }// while
    fichier.close(); // fermeture du fichier
    return true;
}

