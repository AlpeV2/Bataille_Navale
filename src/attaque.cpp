#include<iostream>
#include<assert.h>
#include "attaque.h"
#include"terrain.h"

using namespace std;

Attaque::Attaque(unsigned int coordx,unsigned int coordy) 
{
    coord[0] = coordx;
    coord[1] = coordy;
    tir_pret = 0;
}

Attaque::~Attaque(){}

//permet de verifier si les coordonnées données sont valides pour l'attaque
void Attaque::attaquable(const Terrain& ter) 
{
    if(ter.attaquable_terrain(coord[0],coord[1]))
    tir_pret = 1;
}

//obtenir la coordonnée d'attaque x 
unsigned int Attaque::get_coord_x()const 
{
    return coord[0];
}

//obtenir la coordonnée d'attaque y 
unsigned int Attaque::get_coord_y()const 
{
    return coord[1];
}

//modifie les coordonnées de l'attaque
void Attaque:: set_attaque(unsigned int x,unsigned int y)
{
    coord[0]=x;
    coord[1]=y;
}

void Attaque::test_regression()
{
    Terrain test_terrain;                       //Declaration terrain local pour le test
    Attaque test_attaque(4,8);                  // Declaration d'une attaque sur le terrain test
    assert(test_attaque.get_coord_x()==4);      // On verifie si les coordonnees de l'attaque sont les bonnes
    assert(test_attaque.get_coord_y()==8);
    assert(test_attaque.tir_pret==0);           // On veut verifie si le tire par defaut est bien null
    test_attaque.attaquable(test_terrain);      // On verifie si le tir est possible 
    assert(test_attaque.tir_pret==1);           // On verifie si le tire est bien changé en vrai
    cout<<"fin du test de regression pour attaque passe correctement"<<endl;
}