#ifndef PIECEOPERATEUR_HPP
#define PIECEOPERATEUR_HPP

#include <vector>
#include <utility> 
#include "PieceConcrete.hpp"
#include <iostream>
#include <memory>

using namespace std;

class OperateurDeplacement;

class OperateurRotation;

class OperateurSymetrie;

class PieceOperateur : public Piece {
	public:
	Piece & source;
	pair<int, int>* position;

	PieceOperateur(Piece & source, pair<int,int> * position) 
		: source{source},position{position} {}



	const vector<pair<int, int>*>& getCoordinates() const;

	void trigger(const pair<int,int> * relativePos, Piece &origin);
	
	virtual void mapPosition(pair<int, int> *, int x, int y) const =0; 

	virtual void visit(PieceConcrete &p) const;
	
	virtual void visit(OperateurDeplacement &) const =0;
	virtual void visit(OperateurRotation &) const =0;
	virtual void visit(OperateurSymetrie &) const =0;
	
	virtual void accept(const PieceOperateur &v)=0;

	string getType() const{ return "piece";}
	virtual OrientationDeplacement getSensD() const{return D;}
	virtual OrientationRotation getSensR() const{ return R;}
	virtual OrientationSymetrie getSensS() const {return S;}
	virtual void setSensS(OrientationSymetrie s) {;}
	virtual void setSensD(OrientationDeplacement s) {;}
	virtual void setSensR(OrientationRotation s) {;}
	pair<int,int> * getPosition() const override;
	void setPosition(int x,int y) override;

	static OrientationDeplacement toOrientationD(string s);
	static OrientationRotation toOrientationR(string s);
	static OrientationSymetrie toOrientationS(string s);
	
};

#endif 
