#include "jeu_txt.h"
#include <iostream>
#include <unistd.h>

using namespace std;

//constructeur par defaut de Jeu_txt
Jeu_txt::Jeu_txt(){}

//procédure pour gérer les paramètres du jeu
void Jeu_txt::settings()
{
    //unsigned int nbr_bateau;
    string nb;
    string strx;
    string stry;
    int preset;
    string pre;


    do
    {
        cout<<"Choisir parmi les preset suivant, saisir seulement le chiffre "<<endl;
        cout<<"Preset 1 : 4 Bateaux, 2 bateaux vertical avec longueur 3 et largeur 1, les 2 autres bateaux horizontal avec longueur 1 et largeur 3"<<endl;
        cout<<"Preset 2 : 6 Bateaux, 3 bateaux vertical avec longueur 4 et largeur 2, les 3 autres bateaux horizontal avec longueur 2 et largeur 4"<<endl;
        cout<<"Preset 3 : 8 Bateaux, 3 bateaux vertical avec longueur 3 et largeur 1, 2 bateaux horizontal avec longueur 2 et largeur 3 et les 2 autres bateaux horizontal avec longueur 1 et largeur 2"<<endl;
        getline(cin,pre);
        preset = atoi(pre.c_str());
    }while(!((preset ==1)||(preset==2)||(preset==3)));

    JO.set_bateau_preset(preset); //gestion du nombre, de la taille et du placement des bateaux de l'ordinateur
    JH.set_nbr_bateau_via_preset(preset);

    Bateau B;
    unsigned int x;
    unsigned int y;
    
    string choix_placement;
    cout<<" choix placement : 'oui' autre chose sinon "<<endl;
    getline(cin, choix_placement);
    

    if(choix_placement == "oui")
    {
        cout<<"placement manuel humain"<<endl;
        for (unsigned int i=0;i<JH.get_nombre_bateau();i++)
        {
            do
            {
                cout << "entrer coordonnee x du bateau " << i << endl;
                getline(cin, strx);
                x = atoi(strx.c_str());
                cout << "entrer coordonnee y du bateau " << i << endl;
                getline(cin, stry);
                y = atoi(stry.c_str());
                B.set_coord(x,y);
                //B.set_largeur_longueur(1,3);
                JH.set_bateau_preset_manuelle(preset,i,B);
            }
            while(JH.mauvais_placement(B)||(strx != "0" && x == 0)||(stry != "0" && y == 0));
            JH.set_bateau(B);
            JH.update_map();
        }

    }
    else
    {
        JH.set_bateau_preset_auto(preset);   // positionner les bateaux aléatoires
    }
}
//procédure pour lancer la boucle de jeu
void Jeu_txt::run()
{
    string strx;
    string stry;
    unsigned int x;
    unsigned int y;
    string phase;

    Attaque A;
    cout<<"phase test, si non entrez 'non', sinon autre chose"<<endl;
    getline(cin,phase);
    do
    {
        
        if(phase=="non")    
        {
            do{    
                {   
                    cout << "entrer coordonnee x de l'attaque " << endl;
                    getline(cin, strx);
                    x = atoi(strx.c_str());
                    cout << "entrer coordonnee y de l'attaque " << endl;
                    getline(cin, stry);
                    y = atoi(stry.c_str());
                    A.set_attaque(x,y);
                }
            
            }while(JH.mauvaise_attaque(A,JO)||(stry != "0" && y == 0)); 
        }
        else
        {
            do{
                x = rand()%16;
                y = rand()%16;
                A.set_attaque(x,y);
            }while(JH.mauvaise_attaque(A,JO)||(stry != "0" && y == 0));
        }
        JH.attaquer(A);

        JH.action_humain(JO);
        Affichage_texte(JO.get_terrain(),0); //1 pour afficher les bateau 0 sinon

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

