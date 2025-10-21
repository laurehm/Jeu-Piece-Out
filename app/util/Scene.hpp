#ifndef SCENE_HPP
#define SCENE_HPP

#include <iostream>
#include "../vue/AbstractView.hpp"
#include "../controleur/AbstractController.hpp"

using namespace std;

class Scene {
    public :
        virtual AbstractView &getView() = 0;
        virtual AbstractController &getController() = 0;
};

#endif