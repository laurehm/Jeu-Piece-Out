#ifndef OPERATEURDEPLACEMENT_HPP
#define OPERATEURDEPLACEMENT_HPP

#include <vector>
#include <utility>
#include "PieceOperateur.hpp" 
#include <iostream>

using namespace std;


class OperateurDeplacement : public PieceOperateur
{
	public:
	OrientationDeplacement sens;
	OperateurDeplacement(Piece & source,  pair<int,int> * position, OrientationDeplacement sens);
	virtual void accept(const PieceOperateur &v);
	
	virtual void visit(OperateurDeplacement &x) const;
	virtual void visit(OperateurRotation &x) const;
	virtual void visit(OperateurSymetrie &x) const;
	
	virtual void mapPosition( pair<int, int> * pos,int x, int y) const;
	string getType() const override;
	OrientationDeplacement getSensD() const override;
	void setSensD(OrientationDeplacement s) override;
	static OrientationDeplacement toOrientationD(string s);
};
#endif