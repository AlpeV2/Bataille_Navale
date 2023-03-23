#ifndef _ORDINATEUR_H
#define _ORDINATEUR_H

 
#include "attaque.h"

class Ordinateur {

    public:
    unsigned int aleatoire_x;        //valeur aléatoire de coordonnee x
    unsigned int aleatoire_y;        //valeur aléatoire de coordonnee y

    Ordinateur(){aleatoire_x =0, aleatoire_y = 0;};
    void tir();
    void precision();
    void afficher_tir_val();
    void test_regression();
    
};

#endif 