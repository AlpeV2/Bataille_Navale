#ifndef _ORDINATEUR_H
#define _ORDINATEUR_H

 
#include "attaque.h"

class Ordinateur {

    public:
    int aleatoire_x;
    int aleatoire_y;

    Ordinateur(){aleatoire_x =0, aleatoire_y = 0;};
    void tir();
    void afficher_tir_val();
    
};

#endif 