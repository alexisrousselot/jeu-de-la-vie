#pragma once // eviter les inclusion multiples

// _____________________| CLASSE CELLULE |_____________________

class Cellule //creation de la classe cellule
{
    private:
    bool Vivant;//variable booleenne (true ou false) pour connaitre l'etat de la cellule

    public:
    //declaration du getter
    bool getCellule() const;
    
    //declaration du setter
    void setCellule(bool state);
    
    //declaration du constructeur
    Cellule();
};
