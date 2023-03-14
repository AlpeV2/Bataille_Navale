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
    Bateau h1(4,5);
    cout<<h1.est_en_vie()<<endl;
    Attaque(5,5);
    Terrain();

    return 0;
}