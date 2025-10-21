#ifndef ABSTRACT_VIEW_HPP
#define ABSTRACT_VIEW_HPP

#include <iostream>
#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

namespace projet {
    class Window;
}

class AbstractView {
    protected :
        projet::Window &projetWindow;
        AbstractView(projet::Window& pw) : projetWindow(pw) {}

    public :
        virtual projet::Window &getProjetWindow() final { return projetWindow; }
        virtual void afficher() = 0;
        
        static inline const Color Primary{59, 77, 127};
        static inline const Color Secondary{148, 162, 200};
        static inline const Color Tertiary{246, 248, 255};
};

#endif