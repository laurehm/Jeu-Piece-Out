#include "GameView.hpp"
#include "Window.hpp"
#include "../util/func.cpp"

GameView::GameView(projet::Window& pw, RenderWindow& rw)
            : AbstractView(pw),
                controller(nullptr),
                projetWindow(pw),
                renderWindow(rw) {}


void GameView::setController(GameController* c) {
    controller = c;
}

RenderWindow& GameView::getRenderWindow() {
    return renderWindow;
}


void GameView::afficher() {
    unsigned int width = renderWindow.getSize().x;
    unsigned int height = renderWindow.getSize().y;

    renderWindow.clear(GameView::Tertiary);


    ////////////////
    //  plateau

    afficherPlateau(width, height-height*0.16);


    ////////////////
    //  barre du bas

    RectangleShape bottomBar(Vector2f(width, height * 0.16));
    bottomBar.setFillColor(MenuView::Primary);
    bottomBar.setPosition(0, height * 0.84);

    RectangleShape menuButton(Vector2f(width/4, height * 0.08));
    menuButton.setFillColor(MenuView::Secondary);
    menuButton.setPosition((width/4)*1.5, height * 0.88);

    Font menuFont;
    menuFont.loadFromFile("resources/fonts/Roboto-Regular.ttf");
    
    Text menuText;
    menuText.setFont(menuFont);
    menuText.setString(L"Menu");
    menuText.setCharacterSize(height * 0.04);
    menuText.setFillColor(Color::Black);
    menuText.setStyle(Text::Bold);
    menuText.setPosition((width/2)-(menuText.getLocalBounds().width)/2-2, height * 0.89);


    renderWindow.draw(bottomBar);
    renderWindow.draw(menuButton);
    renderWindow.draw(menuText);

    if (controller->getModel().aGagne()) afficherVictoire();
}

void GameView::afficherPlateau(int width, int height) {
    Plateau &plateau = controller->getModel().getPlateau();

    float tailleCase = width * 0.08;

    for (int y = 0; y < plateau.getHauteur(); ++y) {
        for (int x = 0; x < plateau.getLargeur(); ++x) {
            Color color(Color::White);

            // Définir un rectangle pour représenter la case
            RectangleShape rectangle(Vector2f(tailleCase, tailleCase));

            float peY = (width-plateau.getHauteur()-height)/2;

            float margeX = util::getMarge(width-height, plateau.getLargeur(), tailleCase);
            float margeY = util::getMarge(peY, plateau.getHauteur(), tailleCase);

            rectangle.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
            // rectangle.setPosition(x * tailleCase, y * tailleCase);

            Case& c = plateau.getCase(x, y);
            if (!c.estUtilisee()) {
                rectangle.setFillColor(Color(128, 128, 128)); // cases inutilisées
            } else if (c.estVide()) {
                if(c.estFinale()){
                    int idFinale=c.getFinaleId();
                    color = sf::Color(
                        ((idFinale * 70) % 255) + (255 - ((idFinale * 70) % 255)) * 0.6,
                        ((idFinale * 150) % 255) + (255 - ((idFinale * 150) % 255)) * 0.6,
                        ((idFinale * 200) % 255) + (255 - ((idFinale * 200) % 255)) * 0.6
                    );
                    rectangle.setFillColor(color);
                } else {
                rectangle.setFillColor(Color::White);         // cases vides
                 
                rectangle.setOutlineThickness(0.5);
                rectangle.setOutlineColor(Color(128, 128, 128));
                }
            } else {
                int idPiece = c.getPieceId();
                color = sf::Color((idPiece * 70) % 255, (idPiece * 150) % 255, (idPiece * 200) % 255);
                rectangle.setFillColor(color);
            }

            renderWindow.draw(rectangle);

            if (c.contientAnyOperateur()) {
                for (int id : c.getOperateurIds()) {
                    auto operateur = plateau.operateurs[id-1];
                    if (operateur == nullptr) continue;
                    if (operateur->getType() == "deplacement") {
                        sf::ConvexShape triangle;

                        if (operateur->getSensD() == NORD) {
                            triangle.setPointCount(3);
                            triangle.setPoint(0, sf::Vector2f(tailleCase * 0.5, tailleCase * 0.15));
                            triangle.setPoint(1, sf::Vector2f(tailleCase / 3+1, tailleCase / 3));
                            triangle.setPoint(2, sf::Vector2f((tailleCase / 3)*2-1, tailleCase / 3));
                            triangle.setFillColor(sf::Color::White);
                            triangle.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            renderWindow.draw(triangle);
                        } else if (operateur->getSensD() == SUD) {
                            triangle.setPointCount(3);
                            triangle.setPoint(0, sf::Vector2f(tailleCase * 0.5, tailleCase * 0.85));
                            triangle.setPoint(1, sf::Vector2f(tailleCase / 3+1, (tailleCase / 3)*2));
                            triangle.setPoint(2, sf::Vector2f((tailleCase / 3)*2-1, (tailleCase / 3)*2));
                            triangle.setFillColor(sf::Color::White);
                            triangle.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            renderWindow.draw(triangle);
                        } else if (operateur->getSensD() == EST) {
                            triangle.setPointCount(3);
                            triangle.setPoint(0, sf::Vector2f(tailleCase * 0.85, tailleCase * 0.5));
                            triangle.setPoint(1, sf::Vector2f((tailleCase / 3)*2, tailleCase / 3+1));
                            triangle.setPoint(2, sf::Vector2f((tailleCase / 3)*2, (tailleCase / 3)*2-1));
                            triangle.setFillColor(sf::Color::White);
                            triangle.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            renderWindow.draw(triangle);
                        } else {
                            triangle.setPointCount(3);
                            triangle.setPoint(0, sf::Vector2f(tailleCase * 0.15, tailleCase * 0.5));
                            triangle.setPoint(1, sf::Vector2f(tailleCase / 3, tailleCase / 3+1));
                            triangle.setPoint(2, sf::Vector2f(tailleCase / 3, (tailleCase / 3)*2-1));
                            triangle.setFillColor(sf::Color::White);
                            triangle.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            renderWindow.draw(triangle);
                        }
                    } else if (operateur->getType() == "rotation") {
                        float centreX = x * tailleCase + margeX + tailleCase / 2;
                        float centreY = y * tailleCase + margeY + tailleCase / 2;

                        sf::CircleShape circleExt(tailleCase / 4+1);
                        circleExt.setFillColor(sf::Color::White);
                        circleExt.setPosition(centreX - circleExt.getRadius(), centreY - circleExt.getRadius());

                        sf::CircleShape circleInt(tailleCase / 4-1);
                        circleInt.setFillColor(color);
                        circleInt.setPosition(centreX - circleInt.getRadius(), centreY - circleInt.getRadius());

                        renderWindow.draw(circleExt);
                        renderWindow.draw(circleInt);

                        sf::ConvexShape triangle1, triangle2, triangle3, triangle4;

                        if (operateur->getSensR() == HORAIRE) {
                            triangle1.setPointCount(3);
                            triangle1.setPoint(0, sf::Vector2f((tailleCase / 4)*3, tailleCase * 0.65));
                            triangle1.setPoint(1, sf::Vector2f((tailleCase / 4)*3-3, tailleCase * 0.5));
                            triangle1.setPoint(2, sf::Vector2f((tailleCase / 4)*3+3, tailleCase * 0.5));
                            triangle1.setFillColor(sf::Color::White);
                            triangle1.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            renderWindow.draw(triangle1);

                            triangle2.setPointCount(3);
                            triangle2.setPoint(0, sf::Vector2f((tailleCase / 4)*3-3, tailleCase * 0.5));
                            triangle2.setPoint(1, sf::Vector2f((tailleCase / 4)*3, tailleCase * 0.65));
                            triangle2.setPoint(2, sf::Vector2f((tailleCase / 4)*3-6, tailleCase * 0.65));
                            triangle2.setFillColor(color);
                            triangle2.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            renderWindow.draw(triangle2);

                            triangle3.setPointCount(3);
                            triangle3.setPoint(0, sf::Vector2f(tailleCase / 4+3, tailleCase * 0.5));
                            triangle3.setPoint(1, sf::Vector2f(tailleCase / 4, tailleCase * 0.35));
                            triangle3.setPoint(2, sf::Vector2f(tailleCase / 4+6, tailleCase * 0.35));
                            triangle3.setFillColor(color);
                            triangle3.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            renderWindow.draw(triangle3);

                            triangle4.setPointCount(3);
                            triangle4.setPoint(0, sf::Vector2f(tailleCase / 4, tailleCase * 0.35));
                            triangle4.setPoint(1, sf::Vector2f(tailleCase / 4-3, tailleCase * 0.5));
                            triangle4.setPoint(2, sf::Vector2f(tailleCase / 4+3, tailleCase * 0.5));
                            triangle4.setFillColor(sf::Color::White);
                            triangle4.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            renderWindow.draw(triangle4);

                        } else {
                            triangle1.setPointCount(3);
                            triangle1.setPoint(0, sf::Vector2f(tailleCase / 4, tailleCase * 0.65));
                            triangle1.setPoint(1, sf::Vector2f(tailleCase / 4-3, tailleCase * 0.5));
                            triangle1.setPoint(2, sf::Vector2f(tailleCase / 4+3, tailleCase * 0.5));
                            triangle1.setFillColor(sf::Color::White);
                            triangle1.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            renderWindow.draw(triangle1);

                            triangle2.setPointCount(3);
                            triangle2.setPoint(0, sf::Vector2f(tailleCase / 4+3, tailleCase * 0.5));
                            triangle2.setPoint(1, sf::Vector2f(tailleCase / 4, tailleCase * 0.65));
                            triangle2.setPoint(2, sf::Vector2f(tailleCase / 4+6, tailleCase * 0.65));
                            triangle2.setFillColor(color);
                            triangle2.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            renderWindow.draw(triangle2);

                            triangle3.setPointCount(3);
                            triangle3.setPoint(0, sf::Vector2f((tailleCase / 4)*3-3, tailleCase * 0.5));
                            triangle3.setPoint(1, sf::Vector2f((tailleCase / 4)*3, tailleCase * 0.35));
                            triangle3.setPoint(2, sf::Vector2f((tailleCase / 4)*3-6, tailleCase * 0.35));
                            triangle3.setFillColor(color);
                            triangle3.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            renderWindow.draw(triangle3);

                            triangle4.setPointCount(3);
                            triangle4.setPoint(0, sf::Vector2f((tailleCase / 4)*3, tailleCase * 0.35));
                            triangle4.setPoint(1, sf::Vector2f((tailleCase / 4)*3-3, tailleCase * 0.5));
                            triangle4.setPoint(2, sf::Vector2f((tailleCase / 4)*3+3, tailleCase * 0.5));
                            triangle4.setFillColor(sf::Color::White);
                            triangle4.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            renderWindow.draw(triangle4);
                        }
                    } else if (operateur->getType() == "symetrie") {
                        RectangleShape square(Vector2f(0,0));
                        square.setFillColor(Color::White);
                        square.setPosition(x * tailleCase + margeX , y * tailleCase + margeY );
                        if (operateur->getSensS()==VERTICALE){
                            square.setSize(Vector2f(tailleCase * 0.1, tailleCase ));
                            square.setPosition(x * tailleCase + margeX + tailleCase * 0.4, y * tailleCase + margeY );
                        } else {
                            if(operateur->getSensS()==HORIZONTALE){
                                square.setSize(Vector2f(tailleCase , tailleCase* 0.1 ));
                                square.setPosition(x * tailleCase + margeX , y * tailleCase + margeY + tailleCase * 0.4);
                            }
                        }
                        renderWindow.draw(square);
                    }
                }
                
            }


        }
    }
}

void GameView::afficherVictoire() {
    unsigned int width = renderWindow.getSize().x;
    unsigned int height = renderWindow.getSize().y;

    RectangleShape bg(Vector2f(width, height));
    bg.setFillColor(Color(255, 255, 255, 100));
    bg.setPosition(0, 0);

    renderWindow.draw(bg);

    Font font;
    font.loadFromFile("resources/fonts/Roboto-Regular.ttf");

    Text victoryText;
    victoryText.setFont(font);
    victoryText.setString(L"Victoire");
    victoryText.setCharacterSize(height * 0.2);
    victoryText.setFillColor(GameView::Primary);
    victoryText.setStyle(Text::Bold);
    victoryText.setPosition((width/2)-(victoryText.getLocalBounds().width)/2-2, height * 0.10);

    if (controller->getModel().isNext()) {
        Text nextLevelText;
        nextLevelText.setFont(font);
        nextLevelText.setString(L"Niveau suivant ->");
        nextLevelText.setCharacterSize(height * 0.08);
        nextLevelText.setFillColor(Color::Black);
        nextLevelText.setStyle(Text::Bold);
        nextLevelText.setPosition((width/2)-(nextLevelText.getLocalBounds().width)/2-2, height * 0.4);
        renderWindow.draw(nextLevelText);
    }


    Text menuText;
    menuText.setFont(font);
    menuText.setString(L"<- Autres niveaux");
    menuText.setCharacterSize(height * 0.08);
    menuText.setFillColor(Color::Black);
    menuText.setStyle(Text::Bold);
    menuText.setPosition((width/2)-(menuText.getLocalBounds().width)/2-2, height * 0.6);

    renderWindow.draw(victoryText);
    renderWindow.draw(menuText);
}
