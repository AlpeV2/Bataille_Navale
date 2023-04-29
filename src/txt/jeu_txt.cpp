#include "jeu_txt.h"
#include <iostream>
#include <unistd.h>

using namespace std;

//constructeur par defaut de Jeu_txt
Jeu_txt::Jeu_txt(){}

//procédure pour gérer les paramètres du jeu
void Jeu_txt::settings()
{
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
        JO.set_bateau_preset(preset);
        JH.set_bateau_preset(preset);
    }
    else if(preset==2)
    {
        JO.set_bateau_preset(preset);
        JH.set_bateau_preset(preset);

    }
    else if(preset==3)
    {
        JO.set_bateau_preset(preset);
        JH.set_bateau_preset(preset);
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

