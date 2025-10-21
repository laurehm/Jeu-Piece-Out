#ifndef MENU_HPP
#define MENU_HPP

#include <iostream>
#include "Scene.hpp"
#include "../model/MenuModel.hpp"
#include "../vue/MenuView.hpp"
#include "../controleur/MenuController.hpp"
#include "../model/plateau/ListeNiveauxSingleton.hpp"

using namespace std;

namespace projet {
    class Window;
}

class Menu : public Scene {
    private :
        MenuModel model;
        MenuController controller;
        MenuView view;

    public :
        Menu(projet::Window& pw, RenderWindow& rw, ListeNiveauxSingleton *nvx);

        MenuModel getModel() const;
        AbstractController& getController();
        AbstractView& getView();
};

#endif