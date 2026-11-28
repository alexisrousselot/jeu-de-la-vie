# pragma once
#include<string>
#include<vector>
using namespace std;

class Sauvegarde
{
    private:
        string nom_dossier;
        
    public:
        bool sauvegarder(int iteration, const vector<vector<int>>& matrice);
        Sauvegarde();
        Sauvegarde(const string& dossier);
};
