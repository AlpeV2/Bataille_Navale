#include <iostream>
#include "attaque.h"
#include "bateau.h"
#include "ordinateur.h"
#include "terrain.h"


using namespace std ;


int main (void)
{
    cout << "début du main " << endl;
    Bateau(5,5);
    Attaque(5,5);
    Terrain t;
    t.test_regression();

    
    return 0;
}