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

    do 
    {
        cout << "Choisissez le nombre de bateaux ! " << endl;
        getline(cin, nb);
        nbr_bat = atoi(nb.c_str());

    }while(!(nbr_bat > 0 && nbr_bat < 10) || (nb != "0" && nbr_bat == 0));
    JH.set_nbr_bateau(nbr_bat);
    JO.set_nbr_bateau(nbr_bat);


    for (unsigned int i=0;i<nbr_bat;i++)
    {
        JO.set_bateau();
    }



    Bateau B;
    unsigned int x;
    unsigned int y;

    string choix_placement;
    cout<<"choix placement : 'oui' autre chose sinon "<<endl;
    getline(cin, choix_placement);

    if(choix_placement == "oui")
    {
    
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
                B.set_largeur_longueur(1,3);

            }
            while(JH.mauvais_placement(B)||(strx != "0" && x == 0)||(stry != "0" && y == 0));
            JH.set_bateau(B);
            JH.update_map();
        }
    }
    else
    {
        for (unsigned int i=0;i<nbr_bat;i++)
        {
            do
            {
                x = rand()%16;
                y = rand()%16;
                B.set_coord(x,y);
                B.set_largeur_longueur(1,3);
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

