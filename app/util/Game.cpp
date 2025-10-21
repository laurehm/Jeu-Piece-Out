#include "Game.hpp"
#include "../vue/Window.hpp"

Game::Game(projet::Window& pw, RenderWindow& rw, int n, Plateau &p, bool isNext)
            : model(n, p, isNext), view(pw, rw), controller(model, view) {
    view.setController(&controller);
}

GameModel Game::getModel() const {
    return model;
}

AbstractController &Game::getController() {
    return controller;
}

AbstractView &Game::getView() {
    return view;
}