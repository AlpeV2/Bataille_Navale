#include "jeu_humain.h"
#include "attaque.h"
#include <iostream>
#include<assert.h>

using namespace std;

Jeu_humain::Jeu_humain(){
    Terrain map;
    for(unsigned int i= 0 ;i<map.get_taille_terrain();i++)
    {
        for (unsigned int j= 0 ;j<map.get_taille_terrain();j++)
        {
            assert(map.get_case(i,j)==Terrain::VIDE);
        }
    }
    nombre_bateau = 6;
    ship.resize(nombre_bateau);
    Bateau B;
    for (int i=0;i<nombre_bateau;i++){
        do{
            cout << "entrer coordonnee x du bateau " << i << endl;
            cin >> x;
            cout << "entrer coordonnee y du bateau " << i << endl;
            cin >> y;
            B.set_coord(x,y);
            cout<<B.get_pos_x()<<B.get_pos_y()<<endl;
        }
        while(B.mauvais_placement(map,x,y));
        ship.push_back(B);
        map.modif_case_bateau(ship[i]);

         
    }
    for(unsigned int i= 0 ;i<map.get_taille_terrain();i++)
    {
        for (unsigned int j= 0 ;j<map.get_taille_terrain();j++)
        {
            cout<<i<<" "<<j<<" = "<<(map.get_case(i,j)==Terrain::VIDE)<<endl;
        }
    }
}

Jeu_humain::~Jeu_humain(){}

void Jeu_humain::perdu(){
    fin_jeu = true;
    for(long unsigned int i = 0; i<ship.size(); i++){
        if (ship[i].est_en_vie() == 1){
            fin_jeu = false;
        }
    } 
}

void Jeu_humain::tour_fini(const Attaque &atq){
    if (atq.tir_pret == true)
        fin_tour = true;
}

Attaque Jeu_humain::attaquer(){
    Attaque a(x,y);
    do{
        cout << "entrer coordonnee x de l'attaque " << endl;
        cin >> x;
        cout << "entrer coordonnee y de l'attaque " << endl;
        cin >> y;
        a.set_attaque(x,y);
    }
    while(a.tir_pret == false);
    return a;
}