#include "jeu_ordi.h"
#include "attaque.h"


Jeu_ordi::Jeu_ordi(){
    x = 0;
    y = 0;
    nombre_bateau = 6;
    ship.resize(nombre_bateau);
    Bateau B;
    for (int i=0;i<nombre_bateau;i++){
        do{
            rand_x_y();
        }
        while(mauvais_placement(B,i));
        ship.push_back(Bateau(x,y));
        map.modif_case_bateau(ship[i]);
    }
}


Jeu_ordi::~Jeu_ordi(){}

void Jeu_ordi::perdu(){
    fin_jeu = true;
    for(long unsigned int i = 0; i<ship.size(); i++){
        if (ship[i].est_en_vie() == 1){
            fin_jeu = false;
        }
    } 
}

void Jeu_ordi::rand_x_y(){
    ordi.tir();
    x = ordi.aleatoire_x;
    y = ordi.aleatoire_y;
}

void Jeu_ordi::tour_fini(const Attaque &atq){
    if (atq.tir_pret == true)
        fin_tour = true;
}

Attaque Jeu_ordi::attaquer(){
    Attaque a(x,y);
    do{
        rand_x_y();
        a.set_attaque(x,y);
    }
    while(a.tir_pret == false);
    return a;
}

bool Jeu_ordi::mauvais_placement(const Bateau& B,int i)
{
    bool local = false;

    if(((B.get_pos_x()<0+B.get_longueur())||(B.get_pos_x()>16-B.get_longueur())||(B.get_pos_y()>16-B.get_largeur())||(B.get_pos_y()<0+B.get_largeur())))
            return local = true;
        
    for(int i = B.get_pos_x();i<B.get_largeur()+B.get_pos_x();i++)
    {
        for(int j = B.get_pos_y();j>B.get_pos_y()-B.get_longueur();j--)
        {
           if(map.get_case(i,j)==Terrain::OCCUPE) //1 correspond a occupe
            {
                //cout<<"condition"<<endl;
                return local = true;
            }
        }
    }

    return local;
}