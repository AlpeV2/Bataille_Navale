#include "jeu_ordi.h"

jeu_ordi::jeu_ordi(){
    for (int i=0;i<6;i++){
        ship.push_back( Bateau(rand()));
    }
}

jeu_ordi::~jeu_ordi(){
    delete [] ship;
}

void jeu_ordi::perdu(){
    fin_jeu = true;
    for(int i = 0; i<nombre_bateau; i++){
        if (ship[i].est_en_vie() == 1){
            fin_jeu = false;
        }
    } 
}

void jeu_ordi::tour_fini(const Attaque &atq){
    if (atq.tir_pret() == true)
        fin_tour = true;
}

void jeu_ordi::bateau_alea(){
    ordi.tir();
    x = ordi.aleatoire_x;
    y = ordi.aleatoire_y;
}