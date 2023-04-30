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


void Jeu_humain::set_nbr_bateau_via_preset(const unsigned int preset )
{
    if(preset==1){set_nbr_bateau(4);}
    if(preset==2){set_nbr_bateau(6);}
    if(preset==3){set_nbr_bateau(8);}
}

//procédure qui permet de placer les bateaux automatiquement, et choisi le nombre de bateaux avec longueur et largeur differentes via les presets
void Jeu_humain::set_bateau_preset_auto(const unsigned int preset)
{

    Bateau B;
    unsigned int x;
    unsigned int y;
    cout<<"placement auto"<<endl;
    set_nbr_bateau_via_preset(preset);
    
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

void Jeu_humain::set_bateau_preset_manuelle(const unsigned int preset,unsigned int indice,Bateau &B)
{
    if(preset==1)
    {
        if(indice<2)
        {
            B.set_largeur_longueur(1,3);
        }
        if(indice>=2)
        {
            B.set_largeur_longueur(3,1);
        }
    }
    if(preset==2)
    {
        if(indice<3)
        {
            B.set_largeur_longueur(2,4);
        }
        if(indice>=3)
        {
            B.set_largeur_longueur(4,2);
        }

    }
    if(preset==3)
    {
        if(indice<3)
        {
            B.set_largeur_longueur(1,3);
        }
        if((indice>=3)&&(indice<5))
        {
            B.set_largeur_longueur(3,2);
        }
        if(indice>=5)
        {
            B.set_largeur_longueur(2,1);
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
    Jeu_humain test;
    Jeu_ordi test_ordi;
    
    //test.map.test_regression(); à voir 

    test.set_nbr_bateau(30);
    assert(test.get_nombre_bateau()==30);   //On verifie l'affectation manuellement du nombre de bateau 

    test.set_nbr_bateau_via_preset(1);      //On verifie l'affectation du nombre de bateau par les presets
    assert(test.get_nombre_bateau()==4);

    test.set_nbr_bateau_via_preset(2);
    assert(test.get_nombre_bateau()==6);

    test.set_nbr_bateau_via_preset(3);
    assert(test.get_nombre_bateau()==8);

    test.set_nbr_bateau(0);                 //On verifie si les fonctionnalités pour savoir s'il s'agit de la fin du jeu et de savoir si un bateau est détruit est fonctionnel
    assert(test.perdu()==true);
    assert(test.bateau_detruit()==false);

    test.set_bateau_preset_auto(1);
    assert(test.perdu()==false);

    test.enleve_bateau_vector(1);           //On verifie si la fonctionnalité pour enlever le bateau est fonctionnel 
    assert(test.get_nombre_bateau()==3);

    Attaque test_atq(1,2);                  //On verifie si l'attaque est bien affecté a la donnée membre
    test.attaquer(test_atq);
    assert((test.attaque_membre.get_coord_x()==1)&&(test.attaque_membre.get_coord_y()==2));

    test.modif_case_touche(test_atq);       //On verifie si l'attaque (touché) est bien placé sur la carte
    assert(test.map.get_case(1,2)==Terrain::TOUCHE);

    Attaque test_atq2(15,18);               //On verifie si l'attaque passé est bien placé
    assert(test.mauvaise_attaque(test_atq2,test_ordi)==true);

    Attaque test_atq3(15,12);
    assert(test.mauvaise_attaque(test_atq3,test_ordi)==false);

    test.modif_case_attaque(test_atq3);     //On verifie si l'attaque (tirer) est bien placé sur la carte
    assert(test.map.get_case(15,12)==Terrain::TIRER);

    Bateau test_bat1;
    test_bat1.set_coord(15,25);             //On verifie le positionnement d'un bateau
    assert(test.mauvais_placement(test_bat1)==true);

    Bateau test_bat2;
    test_bat2.set_largeur_longueur(1,2);
    test_bat2.set_coord(0,3);
    assert(test.mauvais_placement(test_bat2)==false);

    Jeu_humain test2;

    test2.set_bateau(test_bat2);            //On verifie si la procédure update fonctionne correctement, en vérifiant les coordonnées du bateau placé
    test2.update_map();
    assert(test2.map.get_case(0,3)==Terrain::OCCUPE);
    assert(test2.map.get_case(0,2)==Terrain::OCCUPE);


    test_bat1.set_coord(0,2);               //On verifie si le bateau est detruit aux bonnes coordonnées
    test.modif_case_detruit(test_bat1);
    assert(test.map.get_case(0,2)==Terrain::DETRUIT);
    assert(test.map.get_case(0,1)==Terrain::DETRUIT);



    //On verifie si le preset mannuelle affecte les bonnes largeurs et les bonnes longueurs aux différenst bateaux
    cout<<"debut preset mannuelle"<<endl;
    Jeu_humain test3;
    Bateau test_bat3;
    for(unsigned int i=0;i<8;i++){
        test3.set_bateau_preset_manuelle(3,i,test_bat3);
        test3.set_bateau(test_bat3);
    }
    for(unsigned int i=0;i<8;i++){
        if(i<3)
        {
            assert(test3.ship[i].get_largeur()==1);
            assert(test3.ship[i].get_longueur()==3);
        }
        if((i>=3)&&(i<5))
        {
            assert(test3.ship[i].get_largeur()==3);
            assert(test3.ship[i].get_longueur()==2);
        }
        if(i>=5)
        {
            assert(test3.ship[i].get_largeur()==2);
            assert(test3.ship[i].get_longueur()==1);
        }
    }

    //On verifie si le preset auto affecte les bonnes largeurs et les bonnes longueurs aux différenst bateaux, et qu'ils positionnent les bateaux correctements
    cout<<"debut preset auto"<<endl;
    Jeu_humain test4;
    test4.set_bateau_preset_auto(3);
    for(unsigned int i=0;i<8;i++){
        if(i<3)
        {
            assert(test4.ship[i].get_largeur()==1);
            assert(test4.ship[i].get_longueur()==3);
        }
        if((i>=3)&&(i<5))
        {
            assert(test4.ship[i].get_largeur()==3);
            assert(test4.ship[i].get_longueur()==2);
        }
        if(i>=5)
        {
            assert(test4.ship[i].get_largeur()==2);
            assert(test4.ship[i].get_longueur()==1);
        }
        assert(test4.mauvais_placement(test4.ship[i])==true);
    }
    cout<<"fin du test de regression pour jeu_humain passe correctement"<<endl;
}