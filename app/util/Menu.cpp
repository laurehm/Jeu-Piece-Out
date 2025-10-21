#include "Menu.hpp"
#include "../vue/Window.hpp"

Menu::Menu(projet::Window& pw, RenderWindow& rw, ListeNiveauxSingleton *nvx)
            : model(nvx), view(pw, rw), controller(model, view) {
    view.setController(&controller);
}

MenuModel Menu::getModel() const {
    return model;
}

AbstractController &Menu::getController() {
    return controller;
}

AbstractView &Menu::getView() {
    return view;
}