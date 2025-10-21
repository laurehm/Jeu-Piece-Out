#ifndef PIECECONCRETE_HPP
#define PIECECONCRETE_HPP

#include "Piece.hpp"
#include <vector>
#include <utility>
#include <iostream>

using namespace std;

class PieceOperateur;

class PieceConcrete : public Piece {
private:
    std::vector<std::pair<int, int>*> coordinates;

public:
    explicit PieceConcrete(const std::vector<std::pair<int, int>*>& coords);
    friend class PieceOperateur;
    const std::vector<std::pair<int, int>*>& getCoordinates() const override;
    void trigger(const std::pair<int, int>* coord, Piece& origin) override;
    void accept(const PieceOperateur& v) override;

};

#endif
