#include <iostream>
#include <cstdlib>
#include "ordinateur.h"

using namespace std;

void Ordinateur::tir()
{
    aleatoire_x = rand()%16;
    aleatoire_y = rand()%16;

}

void Ordinateur :: afficher_tir_val()
{
    cout<<"val de x= "<<aleatoire_x<<endl;
    cout<<"val de y= "<<aleatoire_y<<endl;
}


