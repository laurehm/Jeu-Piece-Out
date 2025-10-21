#ifndef PIECEPLATEAU_HPP
#define PIECEPLATEAU_HPP

#include <iostream>
#include <vector>
#include "../Piece.hpp"

using namespace std;


class PiecePlateau {
    private :
        Piece & source;
        const vector<pair<int, int>*> emplacementFinal;
    public : 

        PiecePlateau(Piece& source, const std::vector<std::pair<int, int>*> coords) 
        : source(source), emplacementFinal(coords) {}

        const std::vector<std::pair<int, int>*>& getCoordinates() const {
            return emplacementFinal;
        }

        Piece& getSource() const {
            return source;
        }

};
#endif