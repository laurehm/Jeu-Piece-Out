#include <iostream>
#include <fstream>
#include <algorithm>
#include "../../libs/json.hpp"
#include "../../model/OperateurDeplacement.hpp"
#include "../../model/OperateurRotation.hpp"
#include "../../model/OperateurSymetrie.hpp"
#include "../../model/plateau/Plateau.hpp"

using json = nlohmann::json;

using namespace std;

vector<pair<int,int>*> getPointedCells(const json &j, string field) {
    vector<pair<int,int>*> res;

    if (!j[field].is_array()) return res;

    for (const auto& p : j[field]) {
        int x = p["x"];
        int y = p["y"];

        res.push_back(new pair(x,y));
    }

    return res;
}

vector<pair<int,int>> getNonPointedCells(const json &j, string field) {
    vector<pair<int,int>> res;

    if (!j[field].is_array()) return res;

    for (const auto& p : j[field]) {
        int x = p["x"];
        int y = p["y"];

        res.push_back({x,y});
    }

    return res;
}

void getNiveau1() {
    ifstream file("resources/levels/niveau1.json");

    json j;
    file >> j;

    cout << "width : " << j["width"] << endl;
    cout << "height : " << j["height"] << endl;

    cout << "unused cells: ";
    vector<pair<int,int>*> unused = getPointedCells(j, "unused_cells");
    for (size_t i=0; i<unused.size(); i++) {
        cout << unused[i]->first << "," << unused[i]->second << " - ";
    }
    cout << endl;

    for (const auto& p : j["pieces"]) {
        cout << "   id: " << p["id"] << endl;

        cout << "   initial_coordinates: ";
        vector<pair<int,int>*> initial = getPointedCells(p, "initial_coordinates");
        for (size_t i=0; i<initial.size(); i++) {
            cout << initial[i]->first << "," << initial[i]->second << " - ";
        }
        cout << endl;

        cout << "   final_coordinates: ";
        vector<pair<int,int>*> final = getPointedCells(p, "final_coordinates");
        for (size_t i=0; i<final.size(); i++) {
            cout << final[i]->first << "," << final[i]->second << " - ";
        }
        cout << endl;

        cout << "   operators: " << endl;
        cout << "       deplacement: " << p["operators"]["deplacement"] << endl;
        cout << "       rotation: " << p["operators"]["rotation"] << endl;
        cout << "       symetrie: " << p["operators"]["symetrie"] << endl;

        cout << "   color: " << p["color"] << endl;

        cout << endl;
    }
}

Plateau importPlateau(int n, bool isNormal) {
        ifstream file;

        if (isNormal) {
            file = ifstream("resources/levels/niveau" + to_string(n) + ".json");
        } else {
            file = ifstream("resources/levels/demo" + to_string(n) + ".json");
        }
        // TODO: si le ficher n'existe pas ?
        if (!file.is_open()) {
            cerr << "Erreur : Impossible d'ouvrir le fichier niveau" << n << ".json\n";
            throw runtime_error("Fichier non trouvé");
        }

        json j;
        file >> j;

        // width : 
        int w = j["width"];
        // height 
        int h = j["height"];

        // unused cells
        vector<pair<int,int>> unused = getNonPointedCells(j, "unused_cells");


        // création du plateau
        Plateau plateau(w, h, unused);

        // pieces

        for (const auto& p : j["pieces"]) {
            // int id = p["id"];
            // string color = p["color"];

            // initial_coordinates
            vector<pair<int,int>*> initial = getPointedCells(p, "initial_coordinates");

            // final_coordinates
            vector<pair<int,int>*> final = getPointedCells(p, "final_coordinates");


            /////////
            // creation de la piece concrete
            // PieceConcrete piece(initial);
            auto piece_shared = make_shared<PieceConcrete>(initial);
            

            /////////
            // ajout des opérateurs

            // deplacement
            json dep = p["operators"]["deplacement"];
            if (!dep.is_null()) {
                for (const auto &d : dep) {
                    pair<int,int> *d_coor = new pair<int,int>(d["case"]["x"], d["case"]["y"]);
                    OrientationDeplacement d_or = OperateurDeplacement::toOrientationD(d["sens"]);
                    // shared_ptr<Piece> pd = make_shared<OperateurDeplacement>(piece, d_coor, d_or);
                    shared_ptr<Piece> pd = make_shared<OperateurDeplacement>(*piece_shared, d_coor, d_or);
                    plateau.ajouterOperateur(pd, d_coor);
                }
            }

            // rotation
            json rot = p["operators"]["rotation"];
            if (!rot.is_null()) {
                pair<int,int> *r_coor = new pair<int,int>(rot["case"]["x"], rot["case"]["y"]);
                OrientationRotation r_or = OperateurRotation::toOrientationR(rot["sens"]);
                shared_ptr<Piece> pr = make_shared<OperateurRotation>(*piece_shared, r_coor, r_or);
                plateau.ajouterOperateur(pr, r_coor);
            }

            // symetrie
            json sym = p["operators"]["symetrie"];
            if (!sym.is_null()) {
                pair<int,int> *s_coor = new pair<int,int>(sym["case"]["x"], sym["case"]["y"]);
                OrientationSymetrie s_or = OperateurSymetrie::toOrientationS(sym["sens"]);
                shared_ptr<Piece> ps = make_shared<OperateurSymetrie>(*piece_shared, s_coor, s_or);
                plateau.ajouterOperateur(ps, s_coor);
            }


            /////////
            // ajout de la piece au plateau
            plateau.ajouterPieceDeplacable(piece_shared);
            // plateau.ajouterPieceDeplacable(make_shared<PieceConcrete>(piece));

            // TODO: créer et ajouter les pieces non déplacables
        }

        if (j.contains("pieces_finales")) {
        for (const auto& pf : j["pieces_finales"]) {
            int sourceIndex = pf["source_index"];
            if (sourceIndex < 0 || sourceIndex >= static_cast<int>(plateau.piecesDeplacables.size())) {
                cerr << "Erreur : Index de source invalide pour une pièce finale : " << sourceIndex << "\n";
                continue;
            }

            auto& source = plateau.piecesDeplacables[sourceIndex];

            // coordonnées finales
            vector<pair<int, int>*> coordsFinales = getPointedCells(pf, "coordinates");

            // création de la pièce finale
            auto piece_finale_shared = make_shared<PiecePlateau>(*source, coordsFinales);
            // PiecePlateau pieceFinale(*source, coordsFinales);

            // ajout de la pièce finale au plateau
            plateau.ajouterPieceFinale(piece_finale_shared);
            // plateau.ajouterPieceFinale(pieceFinale);
        }
    }


        return plateau;
    }

namespace imp {
    
    pair<vector<Plateau>, vector<Plateau>> getAllNiveaux() {
        ifstream file("resources/levels/count.json");

        // json j;
        // file >> j;

        if (!file.is_open()) {
            cerr << "Erreur: Impossible d'ouvrir le fichier JSON." << endl;
            return {{}, {}}; // Retourne des vecteurs vides en cas d'erreur
        }

        json j;
        try {
            file >> j;
        } catch (const json::parse_error& e) {
            cerr << "Erreur de parsing JSON: " << e.what() << endl;
            return {{}, {}}; // Retourne des vecteurs vides en cas d'erreur
        }

        int n = j["normal"];
        int d = j["demo"];

        vector<Plateau> normal;
        vector<Plateau> demo;

        for (int i=0; i<max(n, d); i++) {
            if (i < n) normal.push_back(importPlateau(i+1, true));
            
            if (i < d) demo.push_back(importPlateau(i+1, false));
        }

        return {normal,demo};
    } 
}