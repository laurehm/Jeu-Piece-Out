#include "OperateurRotation.hpp"

OperateurRotation::OperateurRotation(Piece & source, pair<int,int> * position, OrientationRotation sens)
: PieceOperateur(source,nullptr) , sens{sens} {
    for (pair<int,int> *x : source.getCoordinates()){
        if(position->first==x->first && position->second==x->second){
			this->position=x;
		}
		
    }
	if (!this->position) {
        this->position = position;
    }
}


void OperateurRotation::accept(const PieceOperateur &v){
    v.visit(*this);
}

void OperateurRotation::visit(OperateurRotation &x) const{
    // le deplacement ne modifie pas le sens
	x.source.accept(*this); 
}


void OperateurRotation::visit(OperateurDeplacement &x) const{

}
void OperateurRotation::visit(OperateurSymetrie &x) const{

}

void OperateurRotation::mapPosition( pair<int, int> * pos, int x,int y) const {
    int xd =pos->first - x;
    int yd= pos->second - y;
    int xr;
    int yr;
	switch (sens) {
		case ANTIHORAIRE: 
            xr=yd;
            yr=-xd;
            break;
        case HORAIRE: 
            xr=-yd;
            yr=xd; 
            break;
	}
    pos->first=xr+x;
    pos->second=yr+y;
}

string OperateurRotation::getType() const{
    return "rotation";
}

OrientationRotation OperateurRotation::getSensR() const{
    return sens;
}

OrientationRotation OperateurRotation::toOrientationR(string s) {
	if (s.compare("HORAIRE") == 0) {
		return HORAIRE;
	}
	
	return ANTIHORAIRE;
}
void OperateurRotation::setSensR(OrientationRotation s) {
    sens=s;
 }