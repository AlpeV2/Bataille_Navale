#include "jeu_humain.h"
#include "attaque.h"
#include <iostream>

using namespace std;

Jeu_humain::Jeu_humain(){
    nombre_bateau = 6;
    ship.resize(nombre_bateau);
    for (long unsigned int i=0;i<ship.size();i++){
        do{
            cout << "entrer coordonnee x du bateau " << i << endl;
            cin >> x;
            cout << "entrer coordonnee y du bateau " << i << endl;
            cin >> y;
        }
        while(ship[i].mauvais_placement(map,x,y));
        ship.push_back(Bateau(x,y));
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