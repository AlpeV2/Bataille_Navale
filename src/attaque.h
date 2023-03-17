#ifndef ATTAQUE_H
#define ATTAQUE_H
#include "terrain.h"

class Attaque {

public:

    unsigned int coord[2];   //coordonnées pour l'attaque
    bool tir_pret;  //booléen pour la confirmation du tir

    Attaque(unsigned int coordx, unsigned int coordy);
    ~Attaque();

    void test_regression();
    void attaquable(const Terrain& ter);
    void set_attaque(unsigned int x,unsigned int y);
    
    //accesseur pour les coordonnées
    unsigned int get_coord_x()const;
    unsigned int get_coord_y()const;

};

#endif