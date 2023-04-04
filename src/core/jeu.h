#ifndef JEU_H
#define JEU_H

#include "jeu_humain.h"
#include "jeu_ordi.h"
#include "attaque.h"
#include "bateau.h"
#include "terrain.h"
#include "../txt/affichage_texte.h"
#include <iostream>

using namespace std;


class Jeu {

public :
    Jeu_humain JH;
    Jeu_ordi JO;
    Jeu();
    void run();

};

#endif
