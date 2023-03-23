#include "jeu_ordi.h"
#include "attaque.h"
#include <iostream>
#include<assert.h>

using namespace std;


Jeu_ordi::Jeu_ordi()
{
    nombre_bateau = 6;
    Bateau B;
    for (unsigned int i=0;i<nombre_bateau;i++)
        {
            do
                {
                    rand_x_y();
                    B.set_coord(x,y);
                }while(mauvais_placement(B));
            map.modif_case_bateau(B);
            ship.push_back(B);
        }
}


Jeu_ordi::~Jeu_ordi(){}

unsigned int Jeu_ordi::get_nombre_bateau()const
{
    return nombre_bateau;

}

bool Jeu_ordi::perdu()
{
    for(long unsigned int i = 0; i<ship.size(); i++)
    {
        if (ship[i].est_en_vie() == 1){
            return false;
        }
    } 
    return true;
}

bool Jeu_ordi::bateau_detruit()
{
    for (long unsigned int i = 0; i<ship.size();i++)
    {
        if(ship[i].est_en_vie()==false)
        {
           return true;
        }
    }
    return false;
}

void Jeu_ordi::bateau_modif_detruit()
{
    for (long unsigned int i = 0; i<ship.size();i++)
    {
        if(ship[i].est_en_vie()==false)
        {
            map.modif_case_detruit(ship[i]);
            ship.erase(ship.begin()+i);
        }
    }

}



void Jeu_ordi::rand_x_y()
{
    ordi.tir();
    x = ordi.aleatoire_x;
    y = ordi.aleatoire_y;
}

Attaque Jeu_ordi::attaquer(){
    Attaque a(x,y);
    rand_x_y();
    a.set_attaque(x,y);
    return a;
}

bool Jeu_ordi::mauvais_placement(const Bateau& B)
{
    if(((B.get_pos_x()<0)
    ||(B.get_pos_x()>map.get_taille_terrain()-B.get_largeur())
    ||(B.get_pos_y()>map.get_taille_terrain()-1)
    ||(B.get_pos_y()<B.get_longueur()-1)))
    {
        cout << "Bateau hors du terrain" << endl;
        return true;
    }

    for(unsigned int i = B.get_pos_x();i<B.get_largeur()+B.get_pos_x();i++)
    {
        for(unsigned int j = B.get_pos_y();j>B.get_pos_y()-B.get_longueur();j--)
        {
           if(map.get_case(i,j)==Terrain::OCCUPE)
            {
                cout<<"Bateau sur un autre"<<endl;
                return true;
            }
        }
    }

    return false;
}

void Jeu_ordi::affiche_vector()const
{
    cout << "bateaux de l'ordi : " << endl;
    for(long unsigned int i = 0; i< ship.size();i++)
    {
        cout<<"bateau numero "<<i<<" x:"<<ship[i].get_pos_x()<<" "<<"y:"<<ship[i].get_pos_y()<<endl;
    }
    cout << endl;
}

void Jeu_ordi::test_regression()
{
    Jeu_ordi test_ordi;
    cout<<"";




}