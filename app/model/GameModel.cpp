#include "GameModel.hpp"

GameModel::GameModel(int n, Plateau &p, bool isNext)
                : id(n), plateau(p), gagne(false), next(isNext) {}

int GameModel::getId() const {
    return id;
}

Plateau& GameModel::getPlateau() {
    return plateau;
}

bool GameModel::aGagne() const {
    return gagne;
}

void GameModel::setAGagne(bool b) {
    gagne = b;
}


bool GameModel::isNext() const {
    return next;
}

void GameModel::setNext(bool b) {
    next = b;
}

