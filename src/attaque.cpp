#include<iostream>
#include<assert.h>
#include "attaque.h"
#include"terrain.h"

using namespace std;

Attaque::Attaque(int coordx, int coordy) {
    coord[0] = coordx;
    coord[1] = coordy;
    tir_pret = 0;
}

Attaque::~Attaque(){
}
void Attaque::attaquable(const Terrain& ter) {
    if(ter.attaquable_terrain(coord[0],coord[1]))
        tir_pret = 1;
}

int Attaque::get_coord_x()const {
    return coord[0];
}

int Attaque::get_coord_y()const {
    return coord[1];
}

void Attaque:: set_attaque(int x,int y)
{
    coord[0]=x;
    coord[1]=y;
}

void Attaque::test_regression(){
    Terrain test_terrain;
    Attaque test_attaque(4,8);
    assert(test_attaque.get_coord_x()==4);
    assert(test_attaque.get_coord_y()==8);
    assert(test_attaque.tir_pret==0);
    test_attaque.attaquable(test_terrain);
    assert(test_attaque.tir_pret==1);
    cout<<"fin du test de regression pour attaque passe correctement"<<endl;

}