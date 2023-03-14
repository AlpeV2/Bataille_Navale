#include <iostream>
#include "attaque.h"
#include "bateau.h"
#include "ordinateur.h"
#include "terrain.h"


using namespace std ;


int main (void)
{
    cout << "début du main " << endl;
    Bateau test_bateau;
    Terrain test_terrain;
    Attaque test_attaque;
    test_terrain.test_regression();
    test_bateau.test_regression();
    test_attaque.test_regression();

    
    return 0;
}