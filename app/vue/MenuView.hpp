#ifndef MENU_VIEW_HPP
#define MENU_VIEW_HPP

#include <SFML/Graphics.hpp>
#include "AbstractView.hpp"
#include "../model/plateau/Plateau.hpp"
#include "../controleur/MenuController.hpp"

class MenuController;

namespace projet {
    class Window;
}

using namespace std;
using namespace sf;

class MenuView : public AbstractView {
    private :
        MenuController* controller;
        projet::Window &projetWindow;
        RenderWindow& renderWindow;
    
    public :
        MenuView(projet::Window& pw, RenderWindow& rw);

        void setController(MenuController* c);
        RenderWindow& getRenderWindow();

        void afficher() override;
        void afficherNiveaux();
};


#endif