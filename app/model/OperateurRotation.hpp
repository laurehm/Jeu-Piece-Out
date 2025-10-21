#ifndef OPERATEURROTATION_HPP
#define OPERATEURROTATION_HPP

#include <vector>
#include <utility>
#include "PieceOperateur.hpp" 
#include <iostream>

using namespace std;

class OperateurRotation : public PieceOperateur{
    public:
    OrientationRotation sens;
    OperateurRotation(Piece & source,  pair<int,int> * position, OrientationRotation sens);
    virtual void accept(const PieceOperateur &v);
	virtual void visit(OperateurRotation &x) const;
    virtual void visit(OperateurDeplacement &x) const;
    virtual void visit(OperateurSymetrie &x) const;
    virtual void mapPosition( pair<int, int> * pos, int x,int y) const;
    void setSensR(OrientationRotation s) override;
    string getType() const override;
    OrientationRotation getSensR() const override;
    static OrientationRotation toOrientationR(string s);


};
#endif