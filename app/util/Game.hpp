#ifndef GAME_HPP
#define GAME_HPP

#include <iostream>
#include "Scene.hpp"
#include "../model/GameModel.hpp"
#include "../vue/GameView.hpp"
#include "../controleur/GameController.hpp"
#include "../model/plateau/ListeNiveauxSingleton.hpp"

using namespace std;

namespace projet {
    class Window;
}

class Game : public Scene {
    private :
        GameModel model;
        GameController controller;
        GameView view;

    public :
        Game(projet::Window& pw, RenderWindow& rw, int n, Plateau &p, bool isNext);

        GameModel getModel() const;
        AbstractController& getController();
        AbstractView& getView();
};

#endif