#ifndef CASE_HPP
#define CASE_HPP

#include <iostream>
#include <memory>
#include "../PieceOperateur.hpp"
#include "../PieceConcrete.hpp"
using namespace std;


class Case {
public:
    bool utilisee; // Indique si la case est utilisée ou non
    int idPiece;
    int idOperateur;
    vector<int> operateurIds;
    int idFinale;

    Case():  utilisee(true), idPiece(-1), idOperateur(-1),idFinale(-1) {}

    bool estVide();
    bool estFinale();
    bool estUtilisee() const { return utilisee; }
    void setUtilisee(bool valeur) { utilisee = valeur; }
    int getPieceId() const;
    void setPieceId(int i);
    int getFinaleId() const;
    void setFinaleId(int i);

    // version 1 op
    int getOperateurId() const;
    void setOperateurId(int i);
    bool contientOperateur() const;

    // version plusieurs ops
    vector<int> getOperateurIds() const;
    void addOperateurId(int i);
    bool contientAnyOperateur() const;
    void clearOperateurIds();


    /*void setOperateur(const std::shared_ptr<Piece>& op) ;
    void clearOperateur();

    const std::shared_ptr<Piece>& getPiece() const;
    void setPiece(const std::shared_ptr<PieceConcrete> p) ;

    const std::shared_ptr<Piece>& getOperateur() const ;*/

    char afficher() const { return utilisee ? 'O' : 'X'; }
};

#endif
