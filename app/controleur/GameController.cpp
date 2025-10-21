#include "GameController.hpp"
#include "../vue/Window.hpp"
#include "../util/func.cpp"

GameController::GameController(GameModel& m, GameView& v) : model(m), view(v) {}

GameModel& GameController::getModel() const {
    return model;
}

void GameController::gererClick(Vector2i positionSouris) {
    float sourisX = static_cast<float>(positionSouris.x);
    float sourisY = static_cast<float>(positionSouris.y);

    unsigned int width = view.getRenderWindow().getSize().x;
    unsigned int height = width - view.getRenderWindow().getSize().y *0.16;

    if (!model.aGagne()) {
        ////////////////
        //  plateau

        Plateau &plateau = model.getPlateau();

        float tailleCase = width * 0.08;

        for (int y = 0; y < plateau.getHauteur(); ++y) {
            for (int x = 0; x < plateau.getLargeur(); ++x) {
                Case& c = plateau.getCase(x, y);

                if (c.contientAnyOperateur()) {
                    for (int id : c.getOperateurIds()) {
                        auto operateur = plateau.operateurs[id-1];
                        if (operateur == nullptr) continue;

                        float peY = (width-plateau.getHauteur()-height)/2;

                        float margeX = util::getMarge(width-height, plateau.getLargeur(), tailleCase);
                        float margeY = util::getMarge(peY, plateau.getHauteur(), tailleCase);

                        pair<int, int>* op = new pair<int, int>(x, y);

                        if (operateur->getType() == "deplacement") {
                            sf::ConvexShape triangle;

                            if (operateur->getSensD() == NORD) {
                                triangle.setPointCount(3);
                                triangle.setPoint(0, sf::Vector2f(tailleCase * 0.5, tailleCase * 0.15));
                                triangle.setPoint(1, sf::Vector2f(tailleCase / 3+1, tailleCase / 3));
                                triangle.setPoint(2, sf::Vector2f((tailleCase / 3)*2-1, tailleCase / 3));
                                triangle.setFillColor(sf::Color::White);
                                triangle.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            } else if (operateur->getSensD() == SUD) {
                                triangle.setPointCount(3);
                                triangle.setPoint(0, sf::Vector2f(tailleCase * 0.5, tailleCase * 0.85));
                                triangle.setPoint(1, sf::Vector2f(tailleCase / 3+1, (tailleCase / 3)*2));
                                triangle.setPoint(2, sf::Vector2f((tailleCase / 3)*2-1, (tailleCase / 3)*2));
                                triangle.setFillColor(sf::Color::White);
                                triangle.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            } else if (operateur->getSensD() == EST) {
                                triangle.setPointCount(3);
                                triangle.setPoint(0, sf::Vector2f(tailleCase * 0.85, tailleCase * 0.5));
                                triangle.setPoint(1, sf::Vector2f((tailleCase / 3)*2, tailleCase / 3+1));
                                triangle.setPoint(2, sf::Vector2f((tailleCase / 3)*2, (tailleCase / 3)*2-1));
                                triangle.setFillColor(sf::Color::White);
                                triangle.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            } else {
                                triangle.setPointCount(3);
                                triangle.setPoint(0, sf::Vector2f(tailleCase * 0.15, tailleCase * 0.5));
                                triangle.setPoint(1, sf::Vector2f(tailleCase / 3, tailleCase / 3+1));
                                triangle.setPoint(2, sf::Vector2f(tailleCase / 3, (tailleCase / 3)*2-1));
                                triangle.setFillColor(sf::Color::White);
                                triangle.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                            }

                            if (triangle.getGlobalBounds().contains(sourisX, sourisY)) {
                                operateur->trigger(op);
                                if(plateau.verifierPlateau() && plateau.verifierConflitPieces()){
                                    plateau.mAJPlateau();
                                } else {
                                    switch(operateur->getSensD()){
                                        case NORD:
                                            operateur->setSensD(SUD);
                                            op->second--;
                                            operateur->trigger(op);
                                            operateur->setSensD(NORD);
                                            plateau.mAJPlateau();
                                            break;
                                        case SUD:
                                            operateur->setSensD(NORD);
                                            op->second++;
                                            operateur->trigger(op);
                                            operateur->setSensD(SUD);
                                            plateau.mAJPlateau();
                                            break;
                                        case OUEST:
                                            operateur->setSensD(EST);
                                            op->first--;
                                            operateur->trigger(op);
                                            operateur->setSensD(OUEST);
                                            plateau.mAJPlateau();
                                            break;
                                        case EST:
                                            operateur->setSensD(OUEST);
                                            op->first++;
                                            operateur->trigger(op);
                                            operateur->setSensD(EST);
                                            plateau.mAJPlateau();
                                            break;
                                    }
                                }  
                            }

                        } else if (operateur->getType() == "rotation") {
                            CircleShape circle(tailleCase * 0.3);
                            float centreX = x * tailleCase + margeX + tailleCase / 2;
                            float centreY = y * tailleCase + margeY + tailleCase / 2;
                            circle.setPosition(centreX - circle.getRadius(), centreY - circle.getRadius());

                            if (circle.getGlobalBounds().contains(sourisX, sourisY)) {
                                operateur->trigger(op);
                                if(plateau.verifierPlateau() && plateau.verifierConflitPieces()){
                                    plateau.mAJSens(operateur->getSensR(),c.getPieceId());
                                    plateau.mAJPlateau();
                                } else {
                                    switch(operateur->getSensR()){
                                        case HORAIRE:
                                            operateur->setSensR(ANTIHORAIRE);
                                            op->second = 2*y - op->second;
                                            operateur->trigger(op);
                                            operateur->setSensR(HORAIRE);
                                            plateau.mAJPlateau();
                                            break;
                                        case ANTIHORAIRE:
                                            operateur->setSensR(HORAIRE);
                                            op->first = 2*x - op->first;
                                            operateur->trigger(op);
                                            operateur->setSensR(ANTIHORAIRE);
                                            plateau.mAJPlateau();
                                            break;
                                    }
                                }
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

                            if (square.getGlobalBounds().contains(sourisX, sourisY)) {
                                operateur->trigger(op);
                                if(plateau.verifierPlateau() && plateau.verifierConflitPieces()){
                                    plateau.mAJPlateau();
                                } else {
                                    switch(operateur->getSensR()){
                                        case HORIZONTALE:
                                            operateur->setSensS(VERTICALE);
                                            operateur->trigger(op);
                                            operateur->setSensS(HORIZONTALE);
                                            plateau.mAJPlateau();
                                        case VERTICALE:
                                            operateur->setSensS(HORIZONTALE);
                                            operateur->trigger(op);
                                            operateur->setSensS(VERTICALE);
                                            plateau.mAJPlateau();
                                    }
                                }
                            }
                        }
                    }
                }   
            
                plateau.mAJPlateau();
                if (plateau.verifierPiecesPositionFinales() == true) {
                    model.setAGagne(true);
                }
            }
        }


        ////////////////
        //  barre du bas

        RectangleShape menuButton(Vector2f(width/4, width * 0.08));
        menuButton.setPosition((width/4)*1.5, width * 0.88);

        if (menuButton.getGlobalBounds().contains(sourisX, sourisY)) {
            menuSelected();
            return;
        }

    } else {
        if (model.isNext()) {
            RectangleShape nextLevel(Vector2f(width * 0.8, width * 0.1));
            nextLevel.setPosition((width/2)-(nextLevel.getLocalBounds().width)/2-2, width * 0.4);

            if (nextLevel.getGlobalBounds().contains(sourisX, sourisY)) {
                nextLevelSelected();
                return;
            }
        }

        RectangleShape menuEnd(Vector2f(width * 0.8, width * 0.1));
            menuEnd.setPosition((width/2)-(menuEnd.getLocalBounds().width)/2-2, width * 0.6);

        if (menuEnd.getGlobalBounds().contains(sourisX, sourisY)) {
            menuSelected();
            return;
        }

    }

}

void GameController::menuSelected() {
    projet::Window& pw = view.getProjetWindow();
    unique_ptr<Menu> m = pw.initMenu(view.getRenderWindow());
    pw.setCurrentScene(move(m));
}

void GameController::nextLevelSelected() {
    projet::Window& pw = view.getProjetWindow();
    unique_ptr<Game> g = pw.initGame(view.getRenderWindow(), model.getId()+1);
    pw.setCurrentScene(move(g));
}

