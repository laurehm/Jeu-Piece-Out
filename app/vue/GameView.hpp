#ifndef GAME_VIEW_HPP
#define GAME_VIEW_HPP

#include <SFML/Graphics.hpp>
#include "../model/plateau/Plateau.hpp"
#include "../controleur/GameController.hpp"
#include "AbstractView.hpp"

class GameController;

namespace projet {
    class Window;
}

using namespace std;
using namespace sf;

class GameView : public AbstractView {
    private :
        GameController* controller;
        projet::Window &projetWindow;
        RenderWindow& renderWindow;
    
    public :
        GameView(projet::Window& pw, RenderWindow& rw);

        void setController(GameController* c);
        RenderWindow& getRenderWindow();

        void afficher() override;
        void afficherPlateau(int width, int height);
        void afficherVictoire();
};


#endif