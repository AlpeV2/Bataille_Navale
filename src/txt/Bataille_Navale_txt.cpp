#include <iostream>
#include "../core/attaque.h"
#include "../core/bateau.h"
#include "../core/jeu_humain.h"
#include "../core/jeu_ordi.h"
#include "../core/ordinateur.h"
#include "../core/terrain.h"
#include "jeu_txt.h"
#include "affichage_texte.h"
#include <stdlib.h>
#include <time.h>

using namespace std ;


int main (void)
{
    //srand(time(NULL));
    cout << "début du main " << endl;


    Jeu_txt j;
    j.settings();
    j.run();

    return 0;

}