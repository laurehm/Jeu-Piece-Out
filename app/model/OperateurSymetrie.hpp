#ifndef OPERATEURSYMETRIE_HPP
#define OPERATEURSYMETRIE_HPP

#include <vector>
#include <utility>
#include "PieceOperateur.hpp" 
#include <iostream>

using namespace std;

class OperateurSymetrie : public PieceOperateur{
    public:
    OrientationSymetrie sens;
    OperateurSymetrie(Piece & source,  pair<int,int> * position, OrientationSymetrie sens);
    virtual void accept(const PieceOperateur &v);

	virtual void visit(OperateurSymetrie &x) const;
    virtual void visit(OperateurDeplacement &x) const;
    virtual void visit(OperateurRotation &x) const;
    virtual void mapPosition( pair<int, int> * pos,int x,int y) const;
    string getType() const override;
    OrientationSymetrie getSensS() const override;
    void setSensS(OrientationSymetrie s) override;
    static OrientationSymetrie toOrientationS(string s);

};
#endif