#include "ListeNiveauxSingleton.hpp"
#include "../../controleur/util/importPlateau.cpp"

ListeNiveauxSingleton ListeNiveauxSingleton::instance;

ListeNiveauxSingleton::ListeNiveauxSingleton() {
    auto nvx = imp::getAllNiveaux();
    niveaux = nvx.first;
    niveauxDemo = nvx.second;
} 

ListeNiveauxSingleton::ListeNiveauxSingleton(ListeNiveauxSingleton &l) = delete; // et les copies

ListeNiveauxSingleton::~ListeNiveauxSingleton() {} // et la destruction

ListeNiveauxSingleton *ListeNiveauxSingleton::getInstance() {
    return &instance;
}

vector<Plateau>& ListeNiveauxSingleton::getNiveaux() {
    return niveaux;
}

vector<Plateau>& ListeNiveauxSingleton::getNiveauxDemo() {
   return niveauxDemo; 
}  