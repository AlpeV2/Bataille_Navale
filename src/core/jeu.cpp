#include "jeu.h"
#include <iostream>
#include <unistd.h>

using namespace std;


Jeu::Jeu(){};

void Jeu::run()
{
    do
    {
        JH.action_humain(JO);
        Affichage_texte(JO.map,0);

        sleep(5);

        JO.action_ordi(JH);
        Affichage_texte(JH.map,1);

        sleep(5);

    } while (!JH.perdu() && !JO.perdu());
    

    
    if(JH.perdu())
    {
        cout << endl <<  "partie perdu ! dommage ! " << endl;
    }

    if(JO.perdu())
    {
        cout << endl << "partie gagne ! bravo !" << endl;
    }


}

