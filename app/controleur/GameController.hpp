#ifndef GAME_CONTROLLER_HPP
#define GAME_CONTROLLER_HPP

#include "AbstractController.hpp"
#include "../model/GameModel.hpp"
#include "../vue/GameView.hpp"

class GameView;

using namespace std;
using namespace sf;

class GameController : public AbstractController {
    private :
        GameModel& model;
        GameView& view;

    public :
        GameController(GameModel& m, GameView& v);

        GameModel& getModel() const;

        void gererClick(Vector2i positionSouris);
        void menuSelected();
        void nextLevelSelected();
    
};

#endif