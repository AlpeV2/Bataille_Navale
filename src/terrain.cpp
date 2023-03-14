#include "terrain.h"
#include "attaque.h"
#include "bateau.h"
#include <iostream>

using namespace std ;

Terrain::Terrain()
{
    taille_terrain = 16;
    Tableau2D = new CaseEtat* [taille_terrain];
    for(unsigned int i=0;i<taille_terrain;i++)
        Tableau2D[i] = new CaseEtat [taille_terrain];
    for (unsigned int i=0 ; i<taille_terrain ; i++)
    {
        for (unsigned int j=0 ; j<taille_terrain ; j++){
            //cout << "essaye de remplir : " << i << j << endl;
            Tableau2D[i][j] = VIDE;
        }
    }
}

Terrain::~Terrain(){
    for(unsigned int i=0;i<taille_terrain;i++)
        delete [] Tableau2D[i];
    delete [] Tableau2D;

    //cout << "appel destru" << endl;
}


 void Terrain::modif_case_bateau (const Bateau &bat) {
    for (int i = 0; i<bat.get_longueur(); i++)
        Tableau2D[bat.get_pos_x()][bat.get_pos_y()+i] = OCCUPE;

    for (int i = 0; i<bat.get_longueur(); i++)
        Tableau2D[bat.get_pos_x()+i][bat.get_pos_y()] = OCCUPE;
}

void Terrain::modif_case_attaque (const Attaque &att){
    Tableau2D[att.get_coord_x()][att.get_coord_y()] = TIRER;
}