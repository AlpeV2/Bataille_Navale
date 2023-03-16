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
            cout<< "x: " << B.get_pos_x()<<"y: " << B.get_pos_y()<<endl;
        }
        while(mauvais_placement(B));
        map.modif_case_bateau(B);
        ship.push_back(B);
    }
   for(unsigned int i= 0 ;i<map.get_taille_terrain();i++)
        {
        for (unsigned int j= 0 ;j<map.get_taille_terrain();j++)
        {
            cout<<i<<" "<<j<<" = "<<(map.get_case(i,j))<<endl;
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

bool Jeu_humain::mauvais_placement(const Bateau& B)
{
    bool local = false;

    if(((B.get_pos_x()<0+B.get_longueur())||(B.get_pos_x()>16-B.get_longueur())||(B.get_pos_y()>16-B.get_largeur())||(B.get_pos_y()<0+B.get_largeur()))){
        cout << "Bateau hors du terrain" << endl;
        return local = true;
    }
    
    cout << "bateau sur autre : " << (map.get_case(B.get_pos_x(),B.get_pos_y())==Terrain::OCCUPE) << endl;
    if(map.get_case(B.get_pos_x(),B.get_pos_y())==Terrain::OCCUPE)
    {
        cout<<"Bateau sur un autre"<<endl;
        return local = true;
    }

    for(int i = B.get_pos_x();i<B.get_largeur()+B.get_pos_x();i++)
    {
        for(int j = B.get_pos_y();j>B.get_pos_y()-B.get_longueur();j--)
        {
           if(map.get_case(i,j)==Terrain::OCCUPE)
            {
                cout<<"Bateau sur un autre"<<endl;
                return local = true;
            }
        }
    }

    return local;
}
