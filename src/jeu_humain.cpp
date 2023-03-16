#include "jeu_humain.h"
#include "attaque.h"
#include <iostream>
#include<assert.h>

using namespace std;

Jeu_humain::Jeu_humain(){
    Terrain map;
    nombre_bateau = 6;
    //ship.resize(nombre_bateau);
    cout<<" size avant boucle"<<ship.size()<<endl;
    
    Bateau B;
    for (int i=0;i<nombre_bateau;i++){
        do{

            cout << "entrer coordonnee x du bateau " << i << endl;
            cin >> x;
            cout << "entrer coordonnee y du bateau " << i << endl;
            cin >> y;
            B.set_coord(x,y);
            cout<< "x: " << B.get_pos_x()<<" y: " << B.get_pos_y()<<endl;
        }
        while(mauvais_placement(B)==true);
        map.modif_case_bateau(B);
        ship.push_back(B);
        cout<<" size pendant la boucle boucle"<<ship.size()<<endl;
    }
    cout<<"size fin boucle"<<ship.size()<<endl;
    map.affichage_terrain();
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






void Jeu_humain::affiche_vector()const
{
    for(long unsigned int i = 0; i< ship.size();i++)
    {
        cout<<"bateau numero "<<i<<" x:"<<ship[i].get_pos_x()<<" "<<"y:"<<ship[i].get_pos_y()<<endl;
    }
}






void Jeu_humain::test_regression()
{
    
    Bateau test1_bateau(4,2);
    if(mauvais_placement(test1_bateau))
    {
        cout<<"impossible ship 1"<<endl;
    }
    else
    {
        cout<<"modif 1"<<endl;
        map.modif_case_bateau(test1_bateau);
    }
    
    Bateau test2_bateau(4,2);
    if(mauvais_placement(test2_bateau))
    {
        cout<<"impossible ship 2"<<endl;
    }
    else
    {
        cout<<"modif 2"<<endl;
        map.modif_case_bateau(test2_bateau);
    }
    
    Bateau test3_bateau(8,2);
    if(mauvais_placement(test3_bateau))
    {
        cout<<"impossible ship 3"<<endl;
    }
    else
    {
        cout<<"modif 3 "<<endl;
        map.modif_case_bateau(test3_bateau);
    }

    Bateau test4_bateau(4,3);
    if(mauvais_placement(test4_bateau))
    {
        cout<<"impossible ship 4"<<endl;
    }
    else
    {
        cout<<"modif 4"<<endl;
        map.modif_case_bateau(test4_bateau);
    }
    
    map.affichage_terrain();
}