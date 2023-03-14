#ifndef ATTAQUE_H
#define ATTAQUE_H
#include "terrain.h"

class Attaque {

public:

    int coord[2];
    bool tir_pret;

    Attaque(int coordx = 0, int coordy = 0);
    ~Attaque();

    void test_regression();
    void attaquable(const Terrain& ter);

    void set_attaque(int x, int y);
    //accesseur
    int get_coord_x()const;
    int get_coord_y()const;


};

#endif