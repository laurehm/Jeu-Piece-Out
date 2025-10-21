#ifndef LISTE_NIVEAUX_SINGLETON_HPP
#define LISTE_NIVEAUX_SINGLETON_HPP

#include <iostream>
#include <vector>
#include "Plateau.hpp"

using namespace std;

class ListeNiveauxSingleton {

private:
    static ListeNiveauxSingleton instance;
    vector<Plateau> niveaux;
    vector<Plateau> niveauxDemo;

    ListeNiveauxSingleton();
    ListeNiveauxSingleton(ListeNiveauxSingleton &l);
    ~ListeNiveauxSingleton();

public:
    static ListeNiveauxSingleton *getInstance();
    vector<Plateau>& getNiveaux();
    vector<Plateau>& getNiveauxDemo();
};

#endif