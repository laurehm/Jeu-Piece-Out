#ifndef GAME_MODEL_HPP
#define GAME_MODEL_HPP

#include <iostream>
#include <vector>
#include "Plateau.hpp"

using namespace std;

class GameModel {
    private :
        const int id;
        Plateau &plateau;
        bool gagne;
        bool next;

    public : 
        GameModel(int n, Plateau &p, bool isNext);

        int getId() const;
        Plateau &getPlateau();
        bool aGagne() const;
        void setAGagne(bool b);
        bool isNext() const;
        void setNext(bool b);


        

};

#endif