#include "MenuView.hpp"
#include "Window.hpp"
#include "../util/func.cpp"

MenuView::MenuView(projet::Window& pw, RenderWindow& rw)
            : AbstractView(pw),
                controller(nullptr),
                projetWindow(pw),
                renderWindow(rw) {}

void MenuView::setController(MenuController *c) {
    controller = c;
}

RenderWindow& MenuView::getRenderWindow() {
    return renderWindow;
}

void MenuView::afficher() {
    unsigned int width = renderWindow.getSize().x;
    unsigned int height = renderWindow.getSize().y;

    renderWindow.clear(Color::White);

    ////////////////
    //  titre

    Font titleFont;
    titleFont.loadFromFile("resources/fonts/Roboto-Bold.ttf");
    
    Text titleText;
    titleText.setFont(titleFont);
    titleText.setString(L"Piece Out");
    titleText.setCharacterSize(height * 0.08);
    titleText.setFillColor(MenuView::Primary);
    titleText.setPosition((width/2)-(titleText.getLocalBounds().width)/2-2, height * 0.05);

    renderWindow.draw(titleText);


    ////////////////
    //  flèches

    ConvexShape prevPage;
    prevPage.setPointCount(3);
    prevPage.setPoint(0, sf::Vector2f(width * 0.03, height * 0.45));
    prevPage.setPoint(1, sf::Vector2f(width * 0.07, height * 0.41));
    prevPage.setPoint(2, sf::Vector2f(width * 0.07, height * 0.49));
    prevPage.setFillColor(MenuView::Secondary);

    ConvexShape nextPage;
    nextPage.setPointCount(3);
    nextPage.setPoint(0, sf::Vector2f(width * 0.97, height * 0.45));
    nextPage.setPoint(1, sf::Vector2f(width * 0.93, height * 0.41));
    nextPage.setPoint(2, sf::Vector2f(width * 0.93, height * 0.49));
    nextPage.setFillColor(MenuView::Secondary);

    renderWindow.draw(prevPage);
    renderWindow.draw(nextPage);


    ////////////////
    //  niveaux

    RectangleShape niveauRec1(Vector2f(width * 0.35, height * 0.225));
    niveauRec1.setOutlineColor(MenuView::Secondary);
    niveauRec1.setOutlineThickness(2.0F);
    niveauRec1.setFillColor(MenuView::Tertiary);
    niveauRec1.setPosition(width * 0.12, height * 0.20);

    RectangleShape niveauRec2(niveauRec1);
    niveauRec2.setPosition(4+width * 0.53, height * 0.20);

    RectangleShape niveauRec3(niveauRec1);
    niveauRec3.setPosition(width * 0.12, height * 0.50);

    RectangleShape niveauRec4(niveauRec1);
    niveauRec4.setPosition(4+width * 0.53, height * 0.50);

    renderWindow.draw(niveauRec1);
    renderWindow.draw(niveauRec2);
    renderWindow.draw(niveauRec3);
    renderWindow.draw(niveauRec4);
    

    ////////////////
    //  barre du bas

    RectangleShape bottomBar(Vector2f(width, height * 0.16));
    bottomBar.setFillColor(MenuView::Primary);
    bottomBar.setPosition(0, height * 0.84);

    // boutons en bas

    RectangleShape demoButton(Vector2f(width/4, height * 0.08));
    demoButton.setFillColor(MenuView::Secondary);
    demoButton.setPosition((width/4)*1.5, height * 0.88);

    Font demoFont;
    demoFont.loadFromFile("resources/fonts/Roboto-Regular.ttf");
    
    Text demoText;
    demoText.setFont(demoFont);
    demoText.setString(L"Tuto");
    demoText.setCharacterSize(height * 0.04);
    demoText.setFillColor(Color::Black);
    demoText.setStyle(Text::Bold);
    demoText.setPosition((width/2)-(demoText.getLocalBounds().width)/2-2, height * 0.89);

    renderWindow.draw(bottomBar);
    renderWindow.draw(demoButton);
    renderWindow.draw(demoText);

    afficherNiveaux();
}

void MenuView::afficherNiveaux() {
    int page = controller->getModel().getCurrentPage();
    vector<Plateau> niveaux = controller->getModel().getNiveaux();

    unsigned int width = renderWindow.getSize().x;
    unsigned int height = renderWindow.getSize().y;

    int startIdx = 4*page;
    int size = niveaux.size();

    vector<pair<int,int>> recPos = {
        {width * 0.12, height * 0.20},
        {4+width * 0.53, height * 0.20},
        {width * 0.12, height * 0.50},
        {4+width * 0.53, height * 0.50}
    };

    int count=0;
    for (size_t i=startIdx; count<4; i++, count++) {
        if (i >= size) break;
        Plateau &p = niveaux.at(i);

        float tailleCase = width * 0.20 / 8;

        for (int y = 0; y < p.getHauteur(); ++y) {
            for (int x = 0; x < p.getLargeur(); ++x) {

                RectangleShape outline(Vector2f(width * 0.35, height * 0.225));
                outline.setOutlineColor(MenuView::Primary);
                outline.setOutlineThickness(2.0F);
                outline.setFillColor(Color::Transparent);
                outline.setPosition(recPos[count].first, recPos[count].second);

                renderWindow.draw(outline);

                // Définir un rectangle pour représenter la case
                RectangleShape rectangle(Vector2f(tailleCase, tailleCase));

                int margeX = util::getMarge(recPos[count].first + width*0.075, p.getLargeur(), tailleCase);
                int margeY = util::getMarge(recPos[count].second + height*0.0125, p.getHauteur(), tailleCase);
                rectangle.setPosition(x * tailleCase + margeX, y * tailleCase + margeY);
                
                Case& c = p.getCase(x, y);
                if (!c.estUtilisee()) {
                    continue; // cases inutilisées
                } else if (c.estVide()) {
                    rectangle.setFillColor(Color::White);         // cases vides
                    rectangle.setOutlineThickness(0.5);
                    rectangle.setOutlineColor(Color(128, 128, 128));
                } else {
                    int idPiece = c.getPieceId();
                    Color color = sf::Color((idPiece * 70) % 255, (idPiece * 150) % 255, (idPiece * 200) % 255);
                    rectangle.setFillColor(color);
                }

                renderWindow.draw(rectangle);
            }
        }
    }

    if (page > 0) {
        ConvexShape prevPage;
        prevPage.setPointCount(3);
        prevPage.setPoint(0, sf::Vector2f(width * 0.03, height * 0.45));
        prevPage.setPoint(1, sf::Vector2f(width * 0.07, height * 0.41));
        prevPage.setPoint(2, sf::Vector2f(width * 0.07, height * 0.49));
        prevPage.setFillColor(MenuView::Primary);

        renderWindow.draw(prevPage);
    }

    if (startIdx+4 < size) {
        ConvexShape nextPage;
        nextPage.setPointCount(3);
        nextPage.setPoint(0, sf::Vector2f(width * 0.97, height * 0.45));
        nextPage.setPoint(1, sf::Vector2f(width * 0.93, height * 0.41));
        nextPage.setPoint(2, sf::Vector2f(width * 0.93, height * 0.49));
        nextPage.setFillColor(MenuView::Primary);

        renderWindow.draw(nextPage);
    }
}