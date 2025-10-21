#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <iostream>
#include <SFML/Graphics.hpp>
#include "../util/Scene.hpp"
#include "../util/Menu.hpp"
#include "../util/Game.hpp"

using namespace std;
using namespace sf;

namespace projet {

    class Window {
        private :
            unique_ptr<Scene> currentScene;

        public :
            Window();

            void setCurrentScene(unique_ptr<Scene> s);

            void run();
            unique_ptr<Menu> initMenu(RenderWindow &window);
            unique_ptr<Game> initGame(RenderWindow &window, int n);
    };
}

#endif