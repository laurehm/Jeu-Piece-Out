#ifndef MENU_MODEL_HPP
#define MENU_MODEL_HPP

#include <iostream>
#include <vector>
#include "Plateau.hpp"
#include "../model/plateau/ListeNiveauxSingleton.hpp"

using namespace std;

class MenuModel {
    private :
        vector<Plateau> &niveaux;
        vector<Plateau> &niveauxDemo;
        int currentPage;
        int selected;

    public : 
        MenuModel(ListeNiveauxSingleton *nvx);
        
        vector<Plateau> getNiveaux() const;
        vector<Plateau> getNiveauxDemo() const;
        int getCurrentPage() const;
        void setCurrentPage(int n);
        int getSelected() const;
        void setselected(int n);

};

#endif