#include "attaque.h"

Attaque::Attaque(int coordx, int coordy) {
    coord[0] = coordx;
    coord[1] = coordy;
    tir_pret = 0;
}

Attaque::~Attaque(){
    delete [] coord;
}
void Attaque::attaquable(const Terrain& ter) {
    if(ter.attaquable(coord[0],coord[1]))
        tir_pret = 1;
}

int Attaque::get_coord_x()const {
    return coord[0];
}

int Attaque::get_coord_y()const {
    return coord[1];
}