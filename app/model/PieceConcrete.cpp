#include "PieceConcrete.hpp"
#include "PieceOperateur.hpp"

PieceConcrete::PieceConcrete(const std::vector<std::pair<int, int>*>& coords)
    : coordinates(coords) {}

const std::vector<std::pair<int, int>*>& PieceConcrete::getCoordinates() const {
    return coordinates;
}

void PieceConcrete::trigger(const std::pair<int, int>* coord, Piece& origin) {}

void PieceConcrete::accept(const PieceOperateur &v) {
    v.visit(*this);
}
