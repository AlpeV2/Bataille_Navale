#include <iostream>
#include <assert.h>
#include "attaque.h"
#include "terrain.h"

using namespace std;

Attaque::Attaque()
{
    coord[0] = 0;
    coord[1] = 0;
}

Attaque::Attaque(unsigned int coordx,unsigned int coordy) 
{
    coord[0] = coordx;
    coord[1] = coordy;
}   

Attaque::~Attaque(){}

//permet de verifier si les coordonnées données sont valides pour l'attaque
bool Attaque::attaquable(const Terrain& ter) 
{
    return ter.attaquable_terrain(coord[0],coord[1]);
}

//permet d'afficher les coordonnée de l'attaque
void Attaque::affiche_atq()const
{
    cout<<"coord x "<<coord[0]<<" coord y "<<coord[1]<<endl;
}

//obtenir la coordonnée d'attaque x 
unsigned int Attaque::get_coord_x()const {return coord[0];}

//obtenir la coordonnée d'attaque y 
unsigned int Attaque::get_coord_y()const {return coord[1];}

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
    test_attaque.attaquable(test_terrain);      // On verifie si le tir est possible 
    cout<<"fin du test de regression pour attaque passe correctement"<<endl;
}