#include "jeu_ordi.h"
#include "jeu_humain.h"
#include <iostream>
#include <assert.h>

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
                if(i<nombre_bateau/3)
                {
                    B.set_largeur_longueur(1,4);
                }
                else if (i<2*(nombre_bateau/3))
                {
                    B.set_largeur_longueur(4,4);
                }
                else
                {
                    B.set_largeur_longueur(3,1);   
                }
                }while(mauvais_placement(B));
            map.modif_case_bateau(B);
            ship.push_back(B);
        }
}


Jeu_ordi::~Jeu_ordi(){}



//fonction permettant de modfier le terrain
void Jeu_ordi::modif_case_detruit(const Bateau& B)
{
    map.modif_case_detruit(B);
}

void Jeu_ordi::modif_case_touche(const Attaque& atq)
{
    map.modif_case_touche(atq);
}

void Jeu_ordi::modif_case_attaque(const Attaque& atq)
{
    map.modif_case_attaque(atq);
}

//accesseurs
const Terrain& Jeu_ordi::get_terrain()const {return map;}
const Bateau& Jeu_ordi::get_bateau(int i)const {return ship[i];}
Bateau& Jeu_ordi::get_bateau(int i) {return ship[i];}
unsigned int Jeu_ordi::get_nombre_bateau()const {return nombre_bateau;}



void Jeu_ordi::action_ordi(Jeu_humain& JH)
{
    Attaque atqtempO(0,0);
    int id_bateau_touche=-1;
    bool est_toucheO;
    cout << "tour adverse " << endl;

    do
    {
        atqtempO = attaquer();
        
    }while(!atqtempO.attaquable(JH.get_terrain()));

    est_toucheO = false;

    for (unsigned int i = 0; i < JH.get_nombre_bateau() ; i++)
    {
        if(JH.get_bateau(i).touche(atqtempO))
        {
            est_toucheO = true;
            break;
        }
    }
    
    if (est_toucheO)
    {
        if(JH.bateau_detruit())
        {
            JH.modif_case_detruit(JH.get_bateau(id_bateau_touche));
            JH.enleve_bateau_vector(id_bateau_touche);
            cout << "l'ordi a tiré en : (" << atqtempO.get_coord_x() << "," << atqtempO.get_coord_y() << ")" << endl;
            cout<<"l'ordinateur à détruit un de vos bateau"<<endl;
        }
        else
        {
            JH.modif_case_touche(atqtempO);
            cout << "l'ordi a tiré en : (" << atqtempO.get_coord_x() << "," << atqtempO.get_coord_y() << ")" << endl;
            cout << "bateau touché !" << endl;  
        }
            
    }
    else
    {
        JH.modif_case_attaque(atqtempO);
        cout << "l'ordi a tiré en : (" << atqtempO.get_coord_x() << "," << atqtempO.get_coord_y() << ")" << endl;
        cout << "bateau raté !" << endl;
    }
}

bool Jeu_ordi::perdu()
{
    for(long unsigned int i = 0; i<ship.size(); i++)
    {
        if (ship[i].est_en_vie()){
            return false;
        }
    } 
    return true;
}

bool Jeu_ordi::bateau_detruit()
{
    //cout<<"bateau_detruit"<<endl;
    for (long unsigned int i = 0; i<ship.size();i++)
    {
        //cout<<i<<" "<<ship[i].est_en_vie()<<endl;
        if(ship[i].est_en_vie()==false)
        {
           return true;
        }
    }
    return false;
}

void Jeu_ordi::enleve_bateau_vector(int i)
{
    ship.erase(ship.begin()+i);
}



void Jeu_ordi::rand_x_y()
{
    ordi.tir_simple();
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
        return true;
    }
    for(unsigned int i = B.get_pos_x();i<B.get_pos_x()+B.get_largeur();i++)
    {
        for (unsigned int j = B.get_pos_y()-B.get_longueur()+1;j<=B.get_pos_y();j++)
        {
            if(map.get_case(i,j)==Terrain::OCCUPE)
            {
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