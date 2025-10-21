#include "OperateurDeplacement.hpp"

OperateurDeplacement::OperateurDeplacement(Piece & source, pair<int,int> * position, OrientationDeplacement sens)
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


void OperateurDeplacement::accept(const PieceOperateur &v){
    v.visit(*this);
}

void OperateurDeplacement::visit(OperateurDeplacement &x) const{
    // le deplacement ne modifie pas le sens
	x.source.accept(*this); 
}


void OperateurDeplacement::visit(OperateurRotation &x) const{

}
void OperateurDeplacement::visit(OperateurSymetrie &x) const{
	
}

void OperateurDeplacement::mapPosition( pair<int, int> * pos, int x, int) const {
		switch (sens) {
			case NORD : pos->second--; break;
			case SUD : pos->second++; break;
			case EST : pos->first++; break;
			case OUEST : pos->first--; break;
		}
}

string OperateurDeplacement::getType() const{
	return "deplacement";
}

OrientationDeplacement OperateurDeplacement::getSensD() const {
	return sens;
}

OrientationDeplacement OperateurDeplacement::toOrientationD(string s) {
	if (s.compare("NORD") == 0) {
		return NORD;
	} else if (s.compare("EST") == 0) {
		return EST;
	} else if (s.compare("SUD") == 0) {
		return SUD;
	}
	
	return OUEST;
}

void OperateurDeplacement::setSensD(OrientationDeplacement s) {
	sens=s;
}
