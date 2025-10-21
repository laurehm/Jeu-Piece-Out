#include "MenuController.hpp"
#include "../vue/Window.hpp"

MenuController::MenuController(MenuModel& m, MenuView& v) : model(m), view(v) {}

MenuModel& MenuController::getModel() const {
    return model;
}

void MenuController::gererClick(Vector2i positionSouris) {
    float sourisX = static_cast<float>(positionSouris.x);
    float sourisY = static_cast<float>(positionSouris.y);

    unsigned int width = view.getRenderWindow().getSize().x;
    unsigned int height = view.getRenderWindow().getSize().y;

    int page = model.getCurrentPage();

    ////////////////
    //  rectangles

    RectangleShape niveauRec1(Vector2f(width * 0.35, height * 0.225));
    niveauRec1.setOutlineThickness(2.0F);
    niveauRec1.setPosition(width * 0.12, height * 0.20);

    if (niveauRec1.getGlobalBounds().contains(sourisX, sourisY)) {
        model.setselected(0+page*4);
        niveauSelected();
        return;
    }

    RectangleShape niveauRec2(niveauRec1);
    niveauRec2.setPosition(4+width * 0.53, height * 0.20);

    if (niveauRec2.getGlobalBounds().contains(sourisX, sourisY)) {
        model.setselected(1+page*4);
        niveauSelected();
        return;
    }

    RectangleShape niveauRec3(niveauRec1);
    niveauRec3.setPosition(width * 0.12, height * 0.50);

    if (niveauRec3.getGlobalBounds().contains(sourisX, sourisY)) {
        model.setselected(2+page*4);
        niveauSelected();
        return;
    }

    RectangleShape niveauRec4(niveauRec1);
    niveauRec4.setPosition(4+width * 0.53, height * 0.50);

    if (niveauRec4.getGlobalBounds().contains(sourisX, sourisY)) {
        model.setselected(3+page*4);
        niveauSelected();
        return;
    }


    ////////////////
    //  flèches
    
    ConvexShape prevPage;
    prevPage.setPointCount(3);
    prevPage.setPoint(0, sf::Vector2f(width * 0.03, height * 0.45));
    prevPage.setPoint(1, sf::Vector2f(width * 0.07, height * 0.41));
    prevPage.setPoint(2, sf::Vector2f(width * 0.07, height * 0.49));
    
    if (prevPage.getGlobalBounds().contains(sourisX, sourisY)) {
        if (page > 0) {
            model.setCurrentPage(page-1);
            return;
        }
    }

    ConvexShape nextPage;
    nextPage.setPointCount(3);
    nextPage.setPoint(0, sf::Vector2f(width * 0.97, height * 0.45));
    nextPage.setPoint(1, sf::Vector2f(width * 0.93, height * 0.41));
    nextPage.setPoint(2, sf::Vector2f(width * 0.93, height * 0.49));

    if (nextPage.getGlobalBounds().contains(sourisX, sourisY)) {
        int size = model.getNiveaux().size();
        int max = size/4 > page;
        if (page < max) {
            model.setCurrentPage(page+1);
            return;
        }
    } 
}

void MenuController::niveauSelected() {
    projet::Window& pw = view.getProjetWindow();
    unique_ptr<Game> g = pw.initGame(view.getRenderWindow(), model.getSelected());
    pw.setCurrentScene(move(g));
}

