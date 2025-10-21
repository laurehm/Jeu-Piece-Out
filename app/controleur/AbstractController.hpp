#ifndef ABSTRACT_CONTROLLER_HPP
#define ABSTRACT_CONTROLLER_HPP

#include <iostream>
#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

class AbstractController {
    public:
        virtual void gererClick(Vector2i positionSouris) = 0;
};

#endif