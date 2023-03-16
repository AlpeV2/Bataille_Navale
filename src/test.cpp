#include <iostream>
#include "attaque.h"
#include "bateau.h"
#include "jeu_humain.h"
#include "jeu_ordi.h"
#include "ordinateur.h"
#include "terrain.h"
#include <stdlib.h>
#include <time.h>

using namespace std ;


int main (void)
{
    srand(time(NULL));
    cout << "début du main " << endl;
    Bateau test_bateau;
    Terrain test_terrain;
    Attaque test_attaque(5,6);
    Ordinateur test_ordinateur;
    Jeu_humain test_humain;
    test_humain.affiche_vector();
  // test_humain.test_regression();
  //  Jeu_ordi test_ordi;
    
    /*test_terrain.test_regression();
    test_bateau.test_regression();
    test_attaque.test_regression();
    test_ordinateur.tir();
    test_ordinateur.afficher_tir_val();
*/
    
    return 0;
}