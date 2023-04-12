#ifndef JEU_TXT_H
#define JEU_TXT_H

#include "../core/jeu_humain.h"
#include "../core/jeu_ordi.h"
#include "../core/attaque.h"
#include "../core/bateau.h"
#include "../core/terrain.h"
#include "affichage_texte.h"
#include <iostream>

using namespace std;


class Jeu_txt {

public :
    Jeu_humain JH;
    Jeu_ordi JO;
    Jeu_txt();
    void settings();
    void run();
};

#endif
