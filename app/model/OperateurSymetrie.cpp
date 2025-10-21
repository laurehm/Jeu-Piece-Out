#include "OperateurSymetrie.hpp"

OperateurSymetrie::OperateurSymetrie(Piece & source, pair<int,int> * position, OrientationSymetrie sens)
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


void OperateurSymetrie::accept(const PieceOperateur &v){
    v.visit(*this);
}

void OperateurSymetrie::visit(OperateurSymetrie &x) const{
    // le deplacement ne modifie pas le sens
	x.source.accept(*this); 
}


void OperateurSymetrie::visit(OperateurDeplacement &x) const{

}
void OperateurSymetrie::visit(OperateurRotation &x) const{

}

void OperateurSymetrie::mapPosition( pair<int, int> * pos, int x,int y) const {
	switch (sens) {
		case HORIZONTALE: 
            pos->second = 2*y - pos->second;
            break;
        case VERTICALE: 
            pos->first = 2*x - pos->first;
            break;
	}
}

string OperateurSymetrie::getType() const{
    return "symetrie";
}

OrientationSymetrie OperateurSymetrie::getSensS() const{
    return sens;
}

OrientationSymetrie OperateurSymetrie::toOrientationS(string s) {
	if (s.compare("HORIZONTALE") == 0) {
		return HORIZONTALE;
	}
	
	return VERTICALE;
}

void OperateurSymetrie::setSensS(OrientationSymetrie s){
	sens = s;
}