#include "jeu_humain.h"
#include "jeu_ordi.h"
#include "attaque.h"
#include <iostream>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

using namespace std;

//constructeur par défaut de Jeu_humain
Jeu_humain::Jeu_humain(){}

//destructeur de Jeu_humain
Jeu_humain::~Jeu_humain(){}

//procédure qui met à jour les bateaux sur le terrain
void Jeu_humain::update_map()
{
    for (unsigned int i=0;i<ship.size();i++)
    {
        map.modif_case_bateau(ship[i]);
    }
}


//procédure qui permet de placer bateau manuellement ou auto, et choisi le nombre de bateaux avec longueur et largeur differentes via les preset
void Jeu_humain::set_bateau_preset(const unsigned int preset)
{
    if(preset==1)
    {
        cout<<"choix du preset 1"<<endl;
        nombre_bateau = 4;
    }
    else if(preset==2)
    {
        cout<<"choix du preset 2"<<endl;
        nombre_bateau = 6;
    }
    else if(preset==3)
    {
        cout<<"choix du preset 3"<<endl;
        nombre_bateau = 8;
    }


    Bateau B;
    unsigned int x;
    unsigned int y;
    string strx;
    string stry;
    string choix_placement;
    cout<<"choix placement : 'oui' autre chose sinon "<<endl;
    getline(cin, choix_placement);
    cin>>choix_placement;

    if(choix_placement == "oui")
    {
        cout<<"placement manuel humain"<<endl;
        for (unsigned int i=0;i<nombre_bateau;i++)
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
            while(mauvais_placement(B)||(strx != "0" && x == 0)||(stry != "0" && y == 0));
            set_bateau(B);
            update_map();
        }
    }
    else
    {
        cout<<"placement auto"<<endl;
        for (unsigned int i=0;i<nombre_bateau;i++)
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
            }while (mauvais_placement(B));  
            set_bateau(B);
            update_map();
        }
    }
}




//fonction permettant de modfier le terrain
void Jeu_humain::modif_case_detruit(const Bateau& B)
{
    map.modif_case_detruit(B);
}

void Jeu_humain::modif_case_touche(const Attaque& atq)
{
    map.modif_case_touche(atq);
}

void Jeu_humain::modif_case_attaque(const Attaque& atq)
{
    map.modif_case_tirer(atq);
}


//accesseurs
const Terrain& Jeu_humain::get_terrain()const {return map;}
const Bateau& Jeu_humain::get_bateau(int i)const {assert((unsigned int)i<ship.size()); return ship[i];}
Bateau& Jeu_humain::get_bateau(int i) {assert( (unsigned int)i<ship.size()); return ship[i];}
unsigned int Jeu_humain::get_nombre_bateau()const{  return nombre_bateau;}


//mutateurs
void Jeu_humain::set_bateau(Bateau B)
{
    ship.push_back(B);
}

void Jeu_humain::set_nbr_bateau(unsigned int n)
{
    nombre_bateau = n;
}

//boucle de jeu pour le jeu_humain
void Jeu_humain::action_humain(Jeu_ordi &JO)
{
    cout << "votre tour " << endl;
    Attaque atqtempH(0,0);
    bool est_toucheH;
    int id_bateau_touche=-1;

    atqtempH = attaque_membre;

    est_toucheH = false;

    for (unsigned int i = 0; i < JO.get_nombre_bateau() ; i++)
    {
        if(JO.get_bateau(i).touche(atqtempH))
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
            JO.modif_case_detruit(JO.get_bateau(id_bateau_touche));
            cout<<"bien joué bateau détruit"<<endl;
            JO.enleve_bateau_vector(id_bateau_touche);
        }
        else
        {
            JO.modif_case_touche(atqtempH);
            cout << "bateau touché !" << endl;
        }
    }
    else
    {
        JO.modif_case_attaque(atqtempH);
        cout << "bateau raté !" << endl;
    }
}

//fonction qui permet de savoir si l'humain à perdu
bool Jeu_humain::perdu()
{
    for(long unsigned int i = 0; i<ship.size(); i++)
    {
        if (ship[i].est_en_vie()){
            return false;
        }
    } 
    return true;
}

//fonction qui permet de savoir si un batau est détruit
bool Jeu_humain::bateau_detruit()
{
    for (long unsigned int i = 0; i<ship.size();i++)
    {
        if(ship[i].est_en_vie()==false)
        {
           return true;
        }
    }
    return false;
}

//procédure pour enlever le bateau du vector
void Jeu_humain::enleve_bateau_vector(int i)
{
    //cout<<"enleve_bateau_vector ship size avant="<<ship.size()<<endl;
    ship.erase(ship.begin()+i);
    nombre_bateau--;
    //cout<<"enleve_bateau_vector ship size apres="<<ship.size()<<endl;   
}

//procédure pour affecter une attaque à l'attaque membre
void Jeu_humain::attaquer(const Attaque &A)
{
    attaque_membre = A;
}

//fonction qui permet de savoir si l'attaque est juste
bool Jeu_humain::mauvaise_attaque(Attaque A,const Jeu_ordi &JO)
{
    if ((A.get_coord_x()<0)||(A.get_coord_x()>15)||(A.get_coord_y()<0)||(A.get_coord_y()>15))
    {
        return true;
    }

    if (!A.attaquable(JO.get_terrain()))
    {
        return true;
    }
    return false;
}

//fonction qui permet de savoir si le bateau est bien positionné
bool Jeu_humain::mauvais_placement(const Bateau& B)
{
    if(((B.get_pos_x()<0)
    ||(B.get_pos_x()>map.get_taille_terrain()-B.get_largeur())
    ||(B.get_pos_y()>map.get_taille_terrain()-1)
    ||(B.get_pos_y()<B.get_longueur()-1)))
    {
        cout << "Bateau hors du terrain" << endl;
        return true;
    }

    for(unsigned int i = B.get_pos_x();i<B.get_pos_x()+B.get_largeur();i++)
    {
        for (unsigned int j = B.get_pos_y()-B.get_longueur()+1;j<=B.get_pos_y();j++)
        {
            if(map.get_case(i,j)==Terrain::OCCUPE)
            {
                cout<<"Bateau sur un autre"<<endl;
                cout << "En: " << i << ", " << j << std::endl;
                return true;
            }
        }
    }
    
    return false;
}

//procedure pour afficher le vector de bateau et leurs coordonnées
void Jeu_humain::affiche_vector()const
{
    cout << "bateaux du joueur : " << endl;
    for(long unsigned int i = 0; i< ship.size();i++)
    {
        cout<<"bateau numero "<<i<<" x:"<<ship[i].get_pos_x()<<" "<<"y:"<<ship[i].get_pos_y()<<endl;
    }
    cout << endl;
}


//faire test de regression
void Jeu_humain::test_regression()
{

}