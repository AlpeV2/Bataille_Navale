#include "jeu_ordi.h"
#include "attaque.h"


Jeu_ordi::Jeu_ordi(){
    x = 0;
    y = 0;
    nombre_bateau = 6;
    ship.resize(nombre_bateau);
    for (int i=0;i<nombre_bateau;i++){
        do{
            rand_x_y();
        }
        while(ship[i].mauvais_placement(map,x,y));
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