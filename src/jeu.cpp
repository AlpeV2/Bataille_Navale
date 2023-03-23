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

         }while(!tempH.attaquable(JO.map));

         est_toucheH = false;

         for (unsigned int i = 0; i < JO.get_nombre_bateau() ; i++)
         {
            if(JO.ship[i].touche(tempH))
            {
            est_toucheH = true;
            break;
            }
        }
    
        if (est_toucheH)
        {
            if(JO.bateau_detruit())
            {
                JO.bateau_modif_detruit();
                cout<<"bien joué bateau détruit"<<endl;
            }
            else
            {
                JO.map.modif_case_touche(tempH);
                cout << "bateau touché !" << endl;
            }
        }
        else
        {
            JO.map.modif_case_attaque(tempH);
            cout << "bateau raté !" << endl;
        }

        cout << "terrain adverse : " << endl;
        JO.map.affichage_terrain_ordi();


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
        
        }while(!tempO.attaquable(JH.map));


        est_toucheO = false;

        for (unsigned int i = 0; i < JH.get_nombre_bateau() ; i++)
        {
            if(JH.ship[i].touche(tempO))
            {
                est_toucheO = true;
                break;
            }
        }
    
        if (est_toucheO)
        {
            if(JH.bateau_detruit())
            {
                JH.bateau_modif_detruit();
                cout << "l'ordi a tiré en : (" << tempO.get_coord_x() << "," << tempO.get_coord_y() << ")" << endl;
                cout<<"l'ordinateur à détruit un de vos bateau"<<endl;
            }
            else
            {
                JH.map.modif_case_touche(tempO);
                cout << "l'ordi a tiré en : (" << tempO.get_coord_x() << "," << tempO.get_coord_y() << ")" << endl;
                cout << "bateau touché !" << endl;  
            }
            
        }
        else
        {
            JH.map.modif_case_attaque(tempO);
            cout << "l'ordi a tiré en : (" << tempO.get_coord_x() << "," << tempO.get_coord_y() << ")" << endl;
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

