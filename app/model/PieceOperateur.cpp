#include "PieceOperateur.hpp"

const vector<pair<int, int>*>& PieceOperateur::getCoordinates() const {return source.getCoordinates();}

void PieceOperateur::trigger(const pair<int,int> * relativePos, Piece &origin) {
    if (*relativePos==*position) origin.accept(*this);
    else source.trigger(relativePos, origin);
}

void PieceOperateur::visit(PieceConcrete &p) const { 
    int xInit = this->position->first;
    int yInit = this->position->second;
    for (pair<int,int> *x : p.coordinates){
        mapPosition(x,xInit,yInit);
    }
}

pair<int,int> * PieceOperateur::getPosition() const{
    return position;
}

void PieceOperateur::setPosition(int x,int y){
    position->first=x;
    position->second=y;
}

// méthodes static

OrientationDeplacement PieceOperateur::toOrientationD(string s) {
    return NORD;
}

OrientationRotation PieceOperateur::toOrientationR(string s) {
    return HORAIRE;
}

OrientationSymetrie PieceOperateur::toOrientationS(string s) {
    return HORIZONTALE;
}
