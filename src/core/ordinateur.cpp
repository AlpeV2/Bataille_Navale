#include <iostream>
#include <cstdlib>
#include "ordinateur.h"
#include <algorithm>
#include <assert.h>

using namespace std;

//Permet d'affecter des valeurs aleatoire pour le tir
void Ordinateur::tir_simple()
{
    aleatoire_x = rand()%16;
    aleatoire_y = rand()%16;

}

bool Ordinateur::mauvaise_attaque(unsigned int x,unsigned int y)
{   
    if(((x>=0)&&(x<16))&&((y>=0)&&(y<16)))
    {
        return true;
    }
    return false;
}



//Permet d'afficher les valeurs pour le tir
void Ordinateur :: afficher_tir_val()
{
    cout<<"val de x= "<<aleatoire_x<<endl;
    cout<<"val de y= "<<aleatoire_y<<endl;
}

void Ordinateur::liste_coord(const Terrain &ter)
{
    cout<<cible_potentiel.size()<<endl;
    if(cible_potentiel.size()==0)
    {
        do{
            tir_simple();

        }while(!ter.attaquable_terrain(aleatoire_x,aleatoire_y));
        //afficher_tir_val();
    }
    else
    {
        Coord local = cible_potentiel.front();
        aleatoire_x = local.x;
        aleatoire_y = local.y;
        //afficher_tir_val();
        cible_potentiel.erase(cible_potentiel.begin());
    }
    
}

void Ordinateur::affiche_liste() {
    cout<<"_____liste________"<<endl;
    for (unsigned int i=0;i<cible_potentiel.size();i++) {
        cout<<cible_potentiel[i].x<<" "<<cible_potentiel[i].y<<endl;;
    }
    cout<<"__________________"<<endl;
}



void Ordinateur::mise_a_jour_cible_potentiel(const Terrain &ter)
{   
    /*afficher_tir_val();
    cout<<"size : "<<cible_potentiel.size()<<endl;
    */

    unsigned int x = aleatoire_x;
    unsigned int y = aleatoire_y;
    
    if(ter.get_case(x,y)==Terrain::DETRUIT) {
        //enleve_bateau_detruit(local,ter);
    } else {
        if((mauvaise_attaque(x,y+1))&&(ter.attaquable_terrain(x,y+1))) {
            if(find(cible_potentiel.begin(),cible_potentiel.end(),Coord(x,y+1))==cible_potentiel.end())
                cible_potentiel.push_back(Coord(x,y+1));
        }
        if((mauvaise_attaque(x,y-1))&&(ter.attaquable_terrain(x,y-1))){
            if(find(cible_potentiel.begin(),cible_potentiel.end(),Coord(x,y-1))==cible_potentiel.end())
                cible_potentiel.push_back(Coord(x,y-1));
        }
        if((mauvaise_attaque(x+1,y))&&(ter.attaquable_terrain(x+1,y))){
            if(find(cible_potentiel.begin(),cible_potentiel.end(),Coord(x+1,y))==cible_potentiel.end())
                cible_potentiel.push_back(Coord(x+1,y));
        }
        if((mauvaise_attaque(x-1,y))&&(ter.attaquable_terrain(x-1,y))){
            if(find(cible_potentiel.begin(),cible_potentiel.end(),Coord(x-1,y))==cible_potentiel.end())
                cible_potentiel.push_back(Coord(x-1,y));
        }
    }
    //affiche_liste();
} 
    
//revoir le test de regression
void Ordinateur::test_regression()
{
    Ordinateur test_ordi;
    test_ordi.tir_simple();
    assert((test_ordi.aleatoire_x>=0) && (test_ordi.aleatoire_x<16));   // On vérifie si les coordonnées tirées sont comprises entre 0 et 16
    assert((test_ordi.aleatoire_y>=0) && (test_ordi.aleatoire_y<16));
    assert(test_ordi.mauvaise_attaque(test_ordi.aleatoire_x,test_ordi.aleatoire_y)==true); // On verifie si la fonction pour le mauvais tir est fonctionnel
    //test_ordi.afficher_tir_val();
    //Terrain test_terrain;
    cout<<"fin du test de regression pour ordinateur passe correctement"<<endl;
}