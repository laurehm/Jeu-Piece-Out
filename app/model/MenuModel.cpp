#include "MenuModel.hpp"

MenuModel::MenuModel(ListeNiveauxSingleton *nvx) : 
    niveaux(nvx->getNiveaux()), niveauxDemo(nvx->getNiveauxDemo()), currentPage(0), selected(-1) {}

vector<Plateau> MenuModel::getNiveaux() const {
    return niveaux;
}

vector<Plateau> MenuModel::getNiveauxDemo() const {
    return niveauxDemo;
}

int MenuModel::getCurrentPage() const {
    return currentPage;
}

void MenuModel::setCurrentPage(int n) {
    currentPage = n;
}

int MenuModel::getSelected() const {
    return selected;
}

void MenuModel::setselected(int n) {
    selected = n;
}
