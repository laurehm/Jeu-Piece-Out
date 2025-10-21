#include "Case.hpp"
#include <algorithm>


bool Case::estVide(){
    if(idPiece==-1){
        return true;
    } else {
        return false;
    }
}

bool Case::estFinale(){
    if(idFinale==-1){
        return false;
    } else {
        return true;
    }
}

int Case::getPieceId() const{
    return idPiece;
}

void Case::setPieceId(int i){
    idPiece=i;
}

int Case::getFinaleId() const{
    return idFinale;
}

void Case::setFinaleId(int i){
    idFinale=i;
}

int Case::getOperateurId() const{
    return idOperateur;
}

void Case::setOperateurId(int i ){
    idOperateur=i;
}

bool Case::contientOperateur() const { 
    if(idOperateur==-1){
        return false;
    } else {
        return true;
    }
}

vector<int> Case::getOperateurIds() const {
    return operateurIds;
}

void Case::addOperateurId(int i) {
    operateurIds.push_back(i);
}

bool Case::contientAnyOperateur() const {
    return operateurIds.size() > 0;
}

void Case::clearOperateurIds() {
    operateurIds.clear();
}

/*

const std::shared_ptr<Piece>& Case::getOperateur() const{
    return operateur;
}

void Case::setOperateur(const std::shared_ptr<Piece>& op) { 
    operateur = op; 
}

void Case::clearOperateur() { 
    operateur = nullptr; 
}

bool Case::contientOperateur() const { 
    return operateur != nullptr; 
}


// version plusieurs operateurs

void Case::addOperateur(const std::shared_ptr<PieceOperateur>& op){
    operateurs.push_back(op);
}

void Case::removeOperateur(const std::shared_ptr<PieceOperateur>& op){
    // operateurs.erase(remove(operateurs.begin(), operateurs.end(), op), operateurs.end());
    auto it = std::find(operateurs.begin(), operateurs.end(), op);
    if (it != operateurs.end()) {
        operateurs.erase(it);
    }
}

void Case::clearOperateurs(){
    operateurs.clear();
}

bool Case::contientAnyOperateur(){
    return operateurs.size() > 0;
}

const vector<shared_ptr<PieceOperateur>>& Case::getOperateurs() const {
    return operateurs;
}
*/