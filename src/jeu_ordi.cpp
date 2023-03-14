#include "jeu_ordi.h"
#include "attaque.h"


Jeu_ordi::Jeu_ordi(){
    nombre_bateau = 6;
    ship.resize(nombre_bateau);
    for (long unsigned int i=0;i<ship.size();i++){
        if(i==0){
            rand_x_y();
            ship.push_back(Bateau(x,y));
        }
        else{
            do{
                rand_x_y();
            }
            while(ship[i].mauvais_placement(map,x,y));
            ship.push_back(Bateau(x,y));
        }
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