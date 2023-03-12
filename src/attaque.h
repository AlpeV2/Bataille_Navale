#ifndef ATTAQUE_H
#define ATTAQUE_H
#include "terrain.h"

class Attaque {

public:

    int *coord = new int [2];
    bool tir_pret;

    Attaque(int coordx, int coordy);
    ~Attaque();

    //fonction qui vérifie si le tir est possible et change le booleen en fonction
    void attaquable(const Terrain& ter);

    //accesseur
    int get_coord_x()const;
    int get_coord_y()const;


};

#endif