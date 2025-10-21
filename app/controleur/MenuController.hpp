#ifndef MENU_CONTROLLER_HPP
#define MENU_CONTROLLER_HPP

#include "AbstractController.hpp"
#include "../model/MenuModel.hpp"
#include "../vue/MenuView.hpp"

class MenuView;

using namespace std;
using namespace sf;

class MenuController : public AbstractController {
    private :
        MenuModel& model;
        MenuView& view;

    public :
        MenuController(MenuModel& m, MenuView& v);

        MenuModel& getModel() const;

        void gererClick(Vector2i positionSouris) override;

        void niveauSelected();
    
};

#endif