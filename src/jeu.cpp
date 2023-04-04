#include "texte/jeu.h"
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
        Attaque atqtempH(0,0);
        bool est_toucheH;
        int id_bateau_touche=-1;

        do 
        {
            atqtempH = JH.attaquer();

         }while(!atqtempH.attaquable(JO.map));

         est_toucheH = false;

         for (unsigned int i = 0; i < JO.get_nombre_bateau() ; i++)
         {
            if(JO.GetBateau(i).touche(atqtempH))
            {
                id_bateau_touche = i;
                est_toucheH = true;
                break;
            }
        }
    
        if (est_toucheH)
        {
            if(JO.bateau_detruit())
            {
                JO.map.modif_case_detruit(JO.GetBateau(id_bateau_touche));
                cout<<"bien joué bateau détruit"<<endl;
                JO.enleve_bateau_vector(id_bateau_touche);
            }
            else
            {
                JO.map.modif_case_touche(atqtempH);
                cout << "bateau touché !" << endl;
            }
        }
        else
        {
            JO.map.modif_case_attaque(atqtempH);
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

        Attaque atqtempO(0,0);
        bool est_toucheO;
        cout << "tour adverse " << endl;

        do
        {
            atqtempO = JO.attaquer();
        
        }while(!atqtempO.attaquable(JH.map));


        est_toucheO = false;

        for (unsigned int i = 0; i < JH.get_nombre_bateau() ; i++)
        {
            if(JH.GetBateau(i).touche(atqtempO))
            {
                est_toucheO = true;
                break;
            }
        }
    
        if (est_toucheO)
        {
            if(JH.bateau_detruit())
            {
                JH.map.modif_case_detruit(JH.GetBateau(id_bateau_touche));
                JH.enleve_bateau_vector(id_bateau_touche);
                cout << "l'ordi a tiré en : (" << atqtempO.get_coord_x() << "," << atqtempO.get_coord_y() << ")" << endl;
                cout<<"l'ordinateur à détruit un de vos bateau"<<endl;
            }
            else
            {
                JH.map.modif_case_touche(atqtempO);
                cout << "l'ordi a tiré en : (" << atqtempO.get_coord_x() << "," << atqtempO.get_coord_y() << ")" << endl;
                cout << "bateau touché !" << endl;  
            }
            
        }
        else
        {
            JH.map.modif_case_attaque(atqtempO);
            cout << "l'ordi a tiré en : (" << atqtempO.get_coord_x() << "," << atqtempO.get_coord_y() << ")" << endl;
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

