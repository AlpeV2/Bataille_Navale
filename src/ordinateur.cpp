#include <iostream>
#include <cstdlib>
#include "ordinateur.h"

using namespace std;

//Permet d'affecter des valeurs aleatoire pour le tir
void Ordinateur::tir_simple()
{
    aleatoire_x = rand()%16;
    aleatoire_y = rand()%16;

}

//Permet d'afficher les valeurs pour le tir
void Ordinateur :: afficher_tir_val()
{
    cout<<"val de x= "<<aleatoire_x<<endl;
    cout<<"val de y= "<<aleatoire_y<<endl;
}

void Ordinateur::tir_precis()
{
    //if (tir()==Terrain::TOUCHE)


}



void Ordinateur::test_regression()
{
    Ordinateur test_ordi;
    test_ordi.tir_simple();
    test_ordi.afficher_tir_val();
}

