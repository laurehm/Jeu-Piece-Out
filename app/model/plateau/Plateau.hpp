#ifndef PLATEAU_HPP
#define PLATEAU_HPP

#include <vector>
#include <utility>
#include <memory>
#include "Case.hpp"
#include "../PieceConcrete.hpp"
#include "PiecePlateau.hpp"

using namespace std;

class Plateau {
public:
    int largeur, hauteur;
    vector<vector<Case>> cases;
    vector<shared_ptr<PieceConcrete>> piecesDeplacables;
    vector<shared_ptr<Piece>> operateurs;
    // vector<PiecePlateau> piecesFinales;
    vector<shared_ptr<PiecePlateau>> piecesFinales;
    


    Plateau(int w, int h, const vector<pair<int, int>>& inutilisees);
    ~Plateau() = default;

    // Accesseur
    int getHauteur() const;
    int getLargeur() const;
    Case& getCase(int x, int y);
    const Case& getCase(int x, int y) const;
    void mettreAJourCase(int x, int y, int idPiece, const std::shared_ptr<Piece>& operateur);


    // Méthodes
    void afficher() const;
    // void ajouterPieceFinale(const PiecePlateau& piece);
    void ajouterPieceFinale(shared_ptr<PiecePlateau>& piece);
    void ajouterPieceDeplacable(shared_ptr<PieceConcrete> piece);

    void ajouterOperateur(const std::shared_ptr<Piece>& operateur, int x, int y);
    void ajouterOperateur(const std::shared_ptr<Piece>& operateur, pair<int,int>* coor); // celui à garder
    void mAJPlateau();
    void mAJSens(OrientationRotation s,int pieceId);

    bool verifierPlateau() const ;
    bool verifierConflitPieces() const;
    bool verifierPiecesPositionFinales();

};


#endif


