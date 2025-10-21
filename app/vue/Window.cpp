#include "../model/MenuModel.hpp"
#include "MenuView.hpp"
#include "Window.hpp"
#include "../model/plateau/ListeNiveauxSingleton.hpp"

class Menu;

projet::Window::Window() {}

void projet::Window::setCurrentScene(unique_ptr<Scene> s) {
    currentScene = move(s);
}

unique_ptr<Menu> projet::Window::initMenu(RenderWindow &window) {
    // récupération des niveaux
    auto nvx = ListeNiveauxSingleton::getInstance();

    auto menu = make_unique<Menu>(*this, window, nvx);
    
    return menu;
}

unique_ptr<Game> projet::Window::initGame(RenderWindow &window, int n) {
    // récupération des niveaux
    auto nvx = ListeNiveauxSingleton::getInstance();
    
    Plateau &p = nvx->getNiveaux().at(n);

    bool next = true;
    if(nvx->getNiveaux().size() == n+1) next = false;

    auto game = make_unique<Game>(*this, window, n, p, next);
    
    return game;
}

void projet::Window::run() {
    RenderWindow window(VideoMode(600, 600), "Piece Out", Style::Titlebar | Style::Close);

    currentScene = initMenu(window);

    cout << endl;

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }

            Vector2i mousePos = Mouse::getPosition(window);

            if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                currentScene->getController().gererClick(mousePos); 
        	}

            window.clear();
            currentScene->getView().afficher();
            window.display();
        }
    }
}