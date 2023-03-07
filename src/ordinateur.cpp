#include <iostream>
#include <cstdlib>
#include "ordinateur.h"
#include "tour.h"


Attaque ordinateur::tirer(int aleatoire_x, int aleatoire_y)


{
    aleatoire_x = rand() %16;
    aleatoire_y = rand() %16;

    Attaque Tir(aleatoire_x,aleatoire_y);

    return Tir;




}



