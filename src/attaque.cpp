#include <iostream>
#include "attaque.h"

using namespace std;

Attaque::Attaque(int coordx, int coordy) {
    coord[0] = coordx;
    coord[1] = coordy;
    tir_pret = 0;
}

void Attaque::attaquable(Terrain ter) {
    if(ter.attaquable(coord[0],coord[1]))
        tir_pret = 1;
}