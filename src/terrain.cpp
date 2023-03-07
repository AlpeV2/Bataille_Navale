#include "terrain.h"
#include "attaque.h"


Terrain::Terrain()
{
    for (unsigned int i=0 ; i<taille_terrain ; i++)
    {
        for (unsigned int j=0 ; j<taille_terrain ; j++)
            Tableau2D[i][j] = VIDE;
    }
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