#include "Plateau.hpp"
#include <iostream>

Plateau::Plateau(int w, int h, const vector<pair<int, int>>& inutilisees)
    : largeur(w), hauteur(h) {
    cases = vector<vector<Case>>(h, vector<Case>(w, Case()));

    for (const auto& pos : inutilisees) {
        int x = pos.first, y = pos.second;
        if (x >= 0 && x < w && y >= 0 && y < h) {
            cases[y][x].setUtilisee(false); 
        }
    }
}

int Plateau::getHauteur() const{
    return hauteur;
}

int Plateau::getLargeur() const{
    return largeur;
}

Case& Plateau::getCase(int x, int y) {
    if (x >= 0 && x < largeur && y >= 0 && y < hauteur) {
        return cases[y][x];
    }
    throw out_of_range("Position hors du plateau");
}

const Case& Plateau::getCase(int x, int y) const {
    if (x >= 0 && x < largeur && y >= 0 && y < hauteur) {
        return cases[y][x];
    }
    throw out_of_range("Position hors du plateau");
}

void Plateau::mettreAJourCase(int x, int y, int idPiece, const std::shared_ptr<Piece>& operateur) {
    /*if (x >= 0 && x < largeur && y >= 0 && y < hauteur) {
        cases[y][x].setPieceId(idPiece);
        cases[y][x].setOperateur(operateur);
    } else {
        std::cerr << "Coordonnée invalide pour mise à jour : (" << x << ", " << y << ")\n";
    }*/
}

void Plateau::afficher() const {
    // Creer une grille temporaire pour représenter les IDs des pièces
    vector<vector<int>> grille(hauteur, vector<int>(largeur, 0));

    // Placer les pièces déplaçables sur la grille
    for (size_t id = 0; id < piecesDeplacables.size(); ++id) {
        const auto& coords = piecesDeplacables[id]->getCoordinates();
        for (const auto* coord : coords) {
            if (coord->first >= 0 && coord->first < largeur &&
                coord->second >= 0 && coord->second < hauteur &&
                cases[coord->second][coord->first].estUtilisee()) {
                grille[coord->second][coord->first] = id + 1; // ID pièce
            }
        }
    }

    // Affichage des cases (avec distinction inutilisées/utilisées)
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            if (!cases[y][x].estUtilisee()) {
                cout << "  "; // Symboles pour cases inutilisées
            } else if (grille[y][x] == 0) {
                cout << ". "; // Cases vides
            } else {
                cout << grille[y][x] << " "; // ID des pièces
            }
        }
        cout << endl;
    }
}



void Plateau::ajouterPieceDeplacable(shared_ptr<PieceConcrete> piece) {
    piecesDeplacables.push_back(piece);

    int idPiece = piecesDeplacables.size();

    for (const auto& coord : piece->getCoordinates()) {
        int x = coord->first;
        int y = coord->second;

        // verifier que la coordonnée est valide avant de modifier la case
        if (x >= 0 && x < largeur && y >= 0 && y < hauteur) {
            cases[y][x].setPieceId(idPiece);
        } else {
            std::cerr << "Coordonnée hors limites : (" << x << ", " << y << ")\n";
        }
    }

}

/* void Plateau::ajouterPieceFinale(const PiecePlateau& piece) {
    piecesFinales.push_back(piece);
    int idFinale = piecesFinales.size();
    for (const auto& coord : piece.getCoordinates()) {
        int x = coord->first;
        int y = coord->second;

        // verifier que la coordonnée est valide avant de modifier la case
        if (x >= 0 && x < largeur && y >= 0 && y < hauteur) {
            cases[y][x].setFinaleId(idFinale);
        } else {
            std::cerr << "Coordonnée hors limites : (" << x << ", " << y << ")\n";
        }
    }
} */

void Plateau::ajouterPieceFinale(shared_ptr<PiecePlateau>& piece) {
    piecesFinales.push_back(piece);
    int idFinale = piecesFinales.size();
    for (const auto& coord : piece->getCoordinates()) {
        int x = coord->first;
        int y = coord->second;

        // verifier que la coordonnée est valide avant de modifier la case
        if (x >= 0 && x < largeur && y >= 0 && y < hauteur) {
            cases[y][x].setFinaleId(idFinale);
        } else {
            std::cerr << "Coordonnée hors limites : (" << x << ", " << y << ")\n";
        }
    }
}

// unique op
void Plateau::ajouterOperateur(const std::shared_ptr<Piece>& operateur,int x,int y) {
    operateurs.push_back(operateur);

    int idOp = operateurs.size();

    // verifier que la coordonnée est valide avant de modifier la case
    if (x >= 0 && x < largeur && y >= 0 && y < hauteur) {
        cases[y][x].setOperateurId(idOp);
    } else {
        std::cerr << "Coordonnée hors limites : (" << x << ", " << y << ")\n";
    }
}

// multiple ops
void Plateau::ajouterOperateur(const std::shared_ptr<Piece>& operateur, pair<int,int>* coor) {
    operateurs.push_back(operateur);

    int idOp = operateurs.size();

    int x = coor->first;
    int y = coor->second;
    // verifier que la coordonnée est valide avant de modifier la case
    if (x >= 0 && x < largeur && y >= 0 && y < hauteur) {
        cases[y][x].setOperateurId(idOp);
        cases[y][x].addOperateurId(idOp); // nouveau
    } else {
        std::cerr << "Coordonnée hors limites : (" << x << ", " << y << ")\n";
    }
}

void Plateau::mAJPlateau(){
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            cases[y][x].setPieceId(-1);
            cases[y][x].setOperateurId(-1);

            cases[y][x].clearOperateurIds();
        }
    }
    //mise a jour des Pièces
    int idPiece = 1; 
    for (const auto& piece : piecesDeplacables) {
        if (!piece) continue;

        for (const auto& coord : piece->getCoordinates()) {
            int x = coord->first;
            int y = coord->second;

            if (x >= 0 && x < largeur && y >= 0 && y < hauteur) {
                cases[y][x].setPieceId(idPiece);   
            } else {
                std::cerr << "Erreur : Coordonnée hors limites (" << x << ", " << y << ")\n";
            }
        }
        ++idPiece; 
    }

    //mise a jour des operateurs
    
    int idOp = 1; 
    for (const auto& operateur : operateurs) {
        if (!operateur) continue;

        pair<int, int>* pos = operateur->getPosition();
        if (pos) {
            int x = pos->first;
            int y = pos->second;
            if (x >= 0 && x < largeur && y >= 0 && y < hauteur) {
                cases[y][x].setOperateurId(idOp);

                cases[y][x].addOperateurId(idOp);
            } else {
                std::cerr << "Erreur : Coordonnée hors limites (" << x << ", " << y << ")\n";
            }
        }
        ++idOp; 
    }
}

void Plateau::mAJSens(OrientationRotation s,int pieceId){
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            const Case& c = cases[y][x];
            if (c.getPieceId() == pieceId) {
                if(c.contientOperateur()){
                    for (int id : c.getOperateurIds()) {
                        auto operateur = operateurs[id-1];
                        if (operateur->getType() == "deplacement"){
                            if(s==HORAIRE){
                                switch(operateur->getSensD()){
                                    case NORD: operateur->setSensD(EST); break;
                                    case EST: operateur->setSensD(SUD); break;
                                    case SUD: operateur->setSensD(OUEST);break;
                                    case OUEST: operateur->setSensD(NORD); break;
                                }
                            }
                            if(s==ANTIHORAIRE){
                                switch(operateur->getSensD()){
                                    case NORD: operateur->setSensD(OUEST); break;
                                    case OUEST: operateur->setSensD(SUD); break;
                                    case SUD: operateur->setSensD(EST); break;
                                    case EST: operateur->setSensD(NORD);break;
                                }
                            }
                        }
                        if(operateur->getType()=="symetrie"){
                            switch (operateur->getSensD()){
                                case HORIZONTALE: operateur->setSensS(VERTICALE); break;
                                case VERTICALE: operateur->setSensS(HORIZONTALE); break;
                            }
                        }
                    }
                }
            }
        }
    }
}

bool Plateau::verifierPlateau() const {
  

    for (const auto& piece : piecesDeplacables) {
        if (!piece) continue;

        for (const auto& coord : piece->getCoordinates()) {
            int x = coord->first;
            int y = coord->second;
            if (x >= 0 && x < largeur && y >= 0 && y < hauteur) {
                if(!cases[y][x].estUtilisee()){
                    return false;
                }
            } else {
                return false;
            }
        }
    }

    return true;
    
}

bool Plateau::verifierConflitPieces() const {
    for (size_t i = 0; i < piecesDeplacables.size(); ++i) {
        for (size_t j = i + 1; j < piecesDeplacables.size(); ++j) {
            // recuperer les coordonnees des deux pièces
            const auto& coords1 = piecesDeplacables[i]->getCoordinates();
            const auto& coords2 = piecesDeplacables[j]->getCoordinates();

            // verifier si une coordonnée de coords1 est présente dans coords2
            for (const auto& coord1 : coords1) {
                for (const auto& coord2 : coords2) {
                    if (coord1->first == coord2->first && coord1->second == coord2->second) {
                        return false; // Conflit trouvé
                    }
                }
            }
        }
    }
    return true; // Aucun conflit
}

bool Plateau::verifierPiecesPositionFinales() {
    if(piecesFinales.size()==0){
        return false;
    }
    for (auto& pieceFinale : piecesFinales) {
        Piece& source = pieceFinale->getSource();
        // verifier que la source correspond à une pièce deplacable
        bool sourceTrouvee = false;
        vector<pair<int, int>*> coordsActuelles = {};
        for(size_t i = 0; i < piecesDeplacables.size(); ++i){
            if(piecesDeplacables[i]->getCoordinates()==source.getCoordinates()){
                sourceTrouvee=true;
                coordsActuelles = piecesDeplacables[i]->getCoordinates();
                break;
            }
        }

        if (!sourceTrouvee) {
            std::cerr << "Erreur : La source d'une pièce finale n'a pas été trouvée dans les pièces déplaçables.\n";
            return false;
        }

        // comparer les coordonnees actuelles avec les coordonnees finales
        const vector<pair<int, int>*>& coordsFinales = pieceFinale->getCoordinates();

        if (coordsActuelles.size() != coordsFinales.size()) {
            return false; // les tailles des coordonnees ne correspondent pas
        }

        for (size_t i = 0; i < coordsActuelles.size(); ++i) {
            if (coordsActuelles[i]->first != coordsFinales[i]->first ||
                coordsActuelles[i]->second != coordsFinales[i]->second) {
                return false; // une coordonnée ne correspond pas
            }
        }
    }

    return true; // toutes les pieces finales sont à leur position
}

