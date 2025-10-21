#ifndef PIECE_HPP
#define PIECE_HPP

#include <vector>
#include <utility> 
#include <iostream>

using namespace std;

class PieceOperateur;
enum OrientationSymetrie {HORIZONTALE,VERTICALE,S};
enum OrientationRotation {HORAIRE,ANTIHORAIRE,R};
enum OrientationDeplacement {NORD, SUD, EST, OUEST,D};


class Piece {
public:
    virtual void trigger(const std::pair<int, int>* coord, Piece& origin) = 0;
    void trigger(const std::pair<int, int>* coord) { trigger(coord, *this); }
    virtual const std::vector<std::pair<int, int>*>& getCoordinates() const = 0;
    virtual void accept(const PieceOperateur& v) = 0;
    virtual ~Piece() = default; 
    virtual string getType() const{ return "piece";}
	virtual OrientationDeplacement getSensD() const{return D;}
	virtual OrientationRotation getSensR() const{ return R;}
	virtual OrientationSymetrie getSensS() const {return S;}
    virtual void setSensS(OrientationSymetrie s){;}
    virtual void setSensD(OrientationDeplacement s){;}
    virtual void setSensR(OrientationRotation s) {;}
    virtual pair<int,int> * getPosition() const {return new pair<int, int>(0, 0);}
    virtual void setPosition(int x,int y){;}

};

#endif
