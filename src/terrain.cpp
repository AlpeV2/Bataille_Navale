#include <iostream>
#include "terrain.h"

using namespace std; 

Terrain::Terrain()
{
    
    for (unsigned int i=0 ; i<16 ; i ++)
    {
        for (unsigned int j=0 ; j<16 ; j++)
            Tableau2D[i][j]  = VIDE;
    }
}

//void Terrain::modif_case(const bateau &b , const attaque &a, Tableau2D);




