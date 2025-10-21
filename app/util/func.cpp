#include<iostream>

using namespace std;

namespace util {

    static float getMarge(float preexistant, int nbOfPlateauCases, float caseSize) {
            return preexistant + ((8-nbOfPlateauCases)*caseSize)/2;
    }
}