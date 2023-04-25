#include "jeu_txt.h"
#include <iostream>
#include <unistd.h>

using namespace std;

//constructeur par defaut de Jeu_txt
Jeu_txt::Jeu_txt(){}

//procédure pour gérer les paramètres du jeu
void Jeu_txt::settings()
{
    unsigned int nbr_bat;
    string nb;
    string strx;
    string stry;
    int preset;


    do
    {
        cout<<"Choisir parmi les preset suivant, saisir seulement le chiffre "<<endl;
        cout<<"Preset 1 : 4 Bateaux, 2 bateaux vertical avec longueur 3 et largeur 1, les 2 autres bateaux horizontal avec longueur 1 et largeur 3"<<endl;
        cout<<"Preset 2 : 6 Bateaux, 3 bateaux vertical avec longueur 4 et largeur 2, les 3 autres bateaux horizontal avec longueur 2 et largeur 4"<<endl;
        cout<<"Preset 3 : 8 Bateaux, 3 bateaux vertical avec longueur 3 et largeur 1, 2 bateaux horizontal avec longueur 2 et largeur 3 et les 2 autres bateaux horizontal avec longueur 1 et largeur 2"<<endl;   
        cin>>preset;
    }while(!((preset ==1)||(preset==2)||(preset==3)));

    if(preset==1)
    {
        cout<<"preset 1"<<endl;
        nbr_bat = 4;
    }
    else if(preset==2)
    {
        cout<<"preset 2"<<endl;
        nbr_bat = 6;
    }
    else if(preset==3)
    {
        cout<<"preset 3"<<endl;
        nbr_bat = 8;
    }

    JO.set_nbr_bateau(nbr_bat);
    JH.set_nbr_bateau(nbr_bat);

    //cout<<"nbr bateaun "<<nbr_bat<<endl;
    for (unsigned int i=0;i<nbr_bat;i++)
    {
        //cout<<"set ordi "<<i<<endl;
        //JO.set_bateau();
        if(preset==1)
        {
            if(i<2)
            {
                JO.set_bateau(1,3);
            }
            if(i>=2)
            {
                JO.set_bateau(3,1);
            }
        }
        if(preset==2)
        {
            if(i<3)
            {
                JO.set_bateau(2,4);
            }
            if(i>=3)
            {   
                JO.set_bateau(4,2);
            }

        }
        if(preset==3)
        {
            if(i<3)
            {
                JO.set_bateau(1,3);
            }
            if((i>=3)&&(i<5))
            {
                JO.set_bateau(3,2);
            }
            if(i>=5)
            {
                JO.set_bateau(2,1);
            }
        }
    }
    //cout<<"fin set ordi"<<endl;



    Bateau B;
    unsigned int x;
    unsigned int y;

    string choix_placement;
    cout<<"choix placement : 'oui' autre chose sinon "<<endl;
    getline(cin, choix_placement);

    if(choix_placement == "oui")
    {
        cout<<"placement manuel humain"<<endl;
        for (unsigned int i=0;i<nbr_bat;i++)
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
                if(preset==1)
                {
                    if(i<2)
                    {
                        B.set_largeur_longueur(1,3);
                    }
                    if(i>=2)
                    {
                        B.set_largeur_longueur(3,1);
                    }
                }
                if(preset==2)
                {
                    if(i<3)
                    {
                        B.set_largeur_longueur(2,4);
                    }
                    if(i>=3)
                    {
                        B.set_largeur_longueur(4,2);
                    }

                }
                if(preset==3)
                {
                    if(i<3)
                    {
                        B.set_largeur_longueur(1,3);
                    }
                    if((i>=3)&&(i<5))
                    {
                        B.set_largeur_longueur(3,2);
                    }
                    if(i>=5)
                    {
                        B.set_largeur_longueur(2,1);
                    }
                }

            }
            while(JH.mauvais_placement(B)||(strx != "0" && x == 0)||(stry != "0" && y == 0));
            JH.set_bateau(B);
            JH.update_map();
        }
    }
    else
    {
        cout<<"placement auto"<<endl;
        for (unsigned int i=0;i<nbr_bat;i++)
        {
            do
            {
                x = rand()%16;
                y = rand()%16;
                B.set_coord(x,y);
                //B.set_largeur_longueur(1,3);
                if(preset==1)
                {
                    if(i<2)
                    {
                        B.set_largeur_longueur(1,3);
                    }
                    if(i>=2)
                    {
                        B.set_largeur_longueur(3,1);
                    }
                }
                if(preset==2)
                {
                    if(i<3)
                    {
                        B.set_largeur_longueur(2,4);
                    }
                    if(i>=3)
                    {
                        B.set_largeur_longueur(4,2);
                    }

                }
                                if(preset==3)
                {
                    if(i<3)
                    {
                        B.set_largeur_longueur(1,3);
                    }
                    if((i>=3)&&(i<5))
                    {
                        B.set_largeur_longueur(3,2);
                    }
                    if(i>=5)
                    {
                        B.set_largeur_longueur(2,1);
                    }
                }
            }while (JH.mauvais_placement(B));  
            JH.set_bateau(B);
            JH.update_map();
        }
    }

}

//procédure pour lancer la boucle de jeu
void Jeu_txt::run()
{
    string strx;
    string stry;
    unsigned int x;
    unsigned int y;

    Attaque A;

    do
    {    
        do{

            cout << "entrer coordonnee x de l'attaque " << endl;
            getline(cin, strx);
            x = atoi(strx.c_str());
            cout << "entrer coordonnee y de l'attaque " << endl;
            getline(cin, stry);
            y = atoi(stry.c_str());
            A.set_attaque(x,y);
        }while(JH.mauvaise_attaque(A,JO)||(stry != "0" && y == 0)); 

        JH.attaquer(A);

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

