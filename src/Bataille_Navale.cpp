#include <iostream>
#include "attaque.h"
#include "bateau.h"
#include "jeu_humain.h"
#include "jeu_ordi.h"
#include "ordinateur.h"
#include "terrain.h"
#include "texte/jeu.h"
#include <stdlib.h>
#include <time.h>

using namespace std ;


int main (void)
{
    //srand(time(NULL));
    cout << "début du main " << endl;


    Jeu j;
    j.run();

    return 0;

}