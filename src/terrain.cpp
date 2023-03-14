#include "terrain.h"
#include "attaque.h"
#include "bateau.h"
#include <iostream>
#include <assert.h>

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

    cout << "appel destru terrain" << endl;
}


 void Terrain::modif_case_bateau (const Bateau &bat) {
    for (int i = 0; i<bat.get_longueur(); i++)
        Tableau2D[bat.get_pos_x()][bat.get_pos_y()-i] = OCCUPE;

    for (int i = 0; i<bat.get_largeur(); i++)
        Tableau2D[bat.get_pos_x()+i][bat.get_pos_y()] = OCCUPE;
}

void Terrain::modif_case_attaque (const Attaque &att){
    Tableau2D[att.get_coord_x()][att.get_coord_y()] = TIRER;
}

void Terrain::test_regression()
{
    Terrain test_terrain; 
    Bateau test_bateau(4,5);
    Attaque test_attaque(1,2);
    for(unsigned int i= 0 ;i<test_terrain.taille_terrain;i++)
    {
        for (unsigned int j= 0 ;j<test_terrain.taille_terrain;j++)
        {
            assert(test_terrain.Tableau2D[i][j]==VIDE);
        }
    }
    test_terrain.modif_case_bateau(test_bateau);
    if((test_terrain.Tableau2D[4][5]==OCCUPE)&&(test_terrain.Tableau2D[4][4]==OCCUPE))
    {
        cout<<"bien place et modifie par occupe"<<endl;

    }
    else 
    {
        cout<<"probleme avec la procedure"<<endl;
    }

    test_terrain.modif_case_attaque(test_attaque);
    if(test_terrain.Tableau2D[1][2]==TIRER)
    {
        cout<<"coup tire bien modifie"<<endl;
    }
    else
    {
        cout<<"probleme avce la procédure"<<endl;
    }
}