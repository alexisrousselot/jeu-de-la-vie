#pragma once

#include <vector>


class Cellule
{
    private:
    bool Vivant;

    public:
    //getter
    bool getCellule();
    
    //setter
    void setCellule(bool state);
    
    //constructeur
    Cellule();
};