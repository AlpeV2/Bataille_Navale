#include "jeu.h"
#include <iostream>
#include <unistd.h>

using namespace std;


Jeu::Jeu(){};

void Jeu::run()
{

    do 
    {

        //tour de l'humain

    
        cout << "votre tour " << endl;
        Attaque tempH(0,0);
        bool est_toucheH;

        do 
        {
            tempH = JH.attaquer();
            tempH.attaquable(JO.map);

         }while(!tempH.tir_pret);

         est_toucheH = false;

         for (int i = 0; i < 6 ; i++)
         {
            if(JO.ship[i].touche(tempH))
            {
            est_toucheH = true;
            break;
            }
        }
    
        if (est_toucheH)
        {
            JO.map.modif_case_touche(tempH);
            cout << "bateau touché !" << endl;
        }
        else
        {
            JO.map.modif_case_attaque(tempH);
            cout << "bateau raté !" << endl;
        }

        cout << "terrain adverse : " << endl;
        JO.map.affichage_terrain();


        if (JO.perdu())
        {
            break;
        }

        //tour de l'ordi

        sleep(5);

        Attaque tempO(0,0);
        bool est_toucheO;
        cout << "tour adverse " << endl;

        do
        {
            tempO = JO.attaquer();
            tempO.attaquable(JH.map);

        }while(!tempO.tir_pret);


        est_toucheO = false;

        for (int i = 0; i < 6 ; i++)
        {
            if(JH.ship[i].touche(tempO))
            {
                est_toucheO = true;
                break;
            }
        }
    
        if (est_toucheO)
        {
            JH.map.modif_case_touche(tempO);
            cout << "bateau touché !" << endl;
        }
        else
        {
            JH.map.modif_case_attaque(tempO);
            cout << "bateau raté !" << endl;
        }

        cout << "votre terrain : " << endl;
        JH.map.affichage_terrain();


        sleep(5);

    }while(!JH.perdu() && !JO.perdu());

    if(JH.perdu())
    {
        cout << endl <<  "partie perdu ! dommage ! " << endl;
    }

    if(JO.perdu())
    {
        cout << endl << "partie gagne ! bravo !" << endl;
    }


}

