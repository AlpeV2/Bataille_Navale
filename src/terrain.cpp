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
    //cout<<"constructeur terrain"<<endl;
}

Terrain::~Terrain(){
    for(unsigned int i=0;i<taille_terrain;i++)
        delete [] Tableau2D[i];
    delete [] Tableau2D;

    //cout<<"destructeur terrain"<<endl;
}


 void Terrain::modif_case_bateau (const Bateau &bat) {
    for(int i = bat.get_pos_x();i<bat.get_largeur()+bat.get_pos_x();i++)
    {
        for(int j = bat.get_pos_y();j>bat.get_pos_y()-bat.get_longueur();j--)
        {
            Tableau2D[i][j]=OCCUPE;
        }
    }

}
void Terrain::modif_case_attaque (const Attaque &att){
    Tableau2D[att.get_coord_x()][att.get_coord_y()] = TIRER;
}

void Terrain::affichage_terrain()
{
    for(unsigned int i= 0 ;i<taille_terrain;i++)
        {
        for (unsigned int j= 0 ;j<taille_terrain;j++)
        {
            cout<<Tableau2D[j][i]<<" ";
        }
        cout<<endl;
      }
}




void Terrain::test_regression()
{
    Terrain test_terrain; 
    Bateau test_bateau(4,5);
    Bateau test_bateau1(6,5);
    
    for(unsigned int i= 0 ;i<test_terrain.taille_terrain;i++)
    {
        for (unsigned int j= 0 ;j<test_terrain.taille_terrain;j++)
        {
            assert(test_terrain.Tableau2D[i][j]==VIDE);
        }
    }
    test_terrain.modif_case_bateau(test_bateau);
    assert((test_terrain.Tableau2D[4][5]==OCCUPE)&&(test_terrain.Tableau2D[4][4]==OCCUPE));

    test_terrain.modif_case_bateau(test_bateau1);
    assert((test_terrain.Tableau2D[6][5]==OCCUPE)&&(test_terrain.Tableau2D[6][4]==OCCUPE)&&(test_terrain.Tableau2D[6][7]==VIDE));;
  
  for(unsigned int i= 0 ;i<test_terrain.taille_terrain;i++)
    {
        for (unsigned int j= 0 ;j<test_terrain.taille_terrain;j++)
        {
            cout<<(test_terrain.Tableau2D[i][j]);
        }
    }
    

    for(unsigned int i=0;i<test_terrain.taille_terrain;i++)
    {
        for(unsigned int j=0;j<test_terrain.taille_terrain;j++)
        {
            //cout<<"coordonne "<< i<<" "<<j<<" "<<test_terrain.attaquable_terrain(i,j)<<endl;
            assert((test_terrain.attaquable_terrain(i,j)== true));//||(test_terrain.attaquable_terrain(i,j)== true));
        }
    }
    Attaque test_attaque(1,2);
    test_terrain.modif_case_attaque(test_attaque);
    assert(test_terrain.Tableau2D[1][2]==TIRER);

    cout<<"fin du test de regression pour terrain passe correctement"<<endl;
}