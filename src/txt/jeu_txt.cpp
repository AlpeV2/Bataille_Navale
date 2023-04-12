#include "jeu_txt.h"
#include <iostream>
#include <unistd.h>

using namespace std;


Jeu::Jeu(){};

void Jeu::run()
{
    do
    {
        JH.action_humain(JO);
        Affichage_texte(JO.get_terrain(),1); //1 pour afficher les bateau 0 sinon

        //sleep(5);

        JO.action_ordi(JH);
        Affichage_texte(JH.get_terrain(),1);

        //sleep(5);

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

