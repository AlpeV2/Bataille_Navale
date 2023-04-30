#include "jeu_ordi.h"
#include "jeu_humain.h"
#include <iostream>
#include <assert.h>

using namespace std;


Jeu_ordi::Jeu_ordi(){}

Jeu_ordi::~Jeu_ordi(){}


void Jeu_ordi::set_bateau(unsigned int largeur,unsigned int longueur)
{
    Bateau B;
    do
    {
        rand_x_y();
        B.set_coord(x,y);
        B.set_largeur_longueur(largeur,longueur);   

    }while(mauvais_placement(B));
    map.modif_case_bateau(B);
    ship.push_back(B);

}

void Jeu_ordi::set_nbr_bateau_via_preset(const unsigned int preset )
{
    if(preset==1){set_nbr_bateau(4);}
    if(preset==2){set_nbr_bateau(6);}
    if(preset==3){set_nbr_bateau(8);}
}

void Jeu_ordi::set_bateau_preset(const unsigned int preset)
{
    set_nbr_bateau_via_preset(preset);
    for (unsigned int i=0;i<nombre_bateau;i++)
    {
        //cout<<"set ordi "<<i<<endl;
        //JO.set_bateau();
        if(preset==1)
        {
            if(i<2)
            {
                set_bateau(1,3);
            }
            if(i>=2)
            {
                set_bateau(3,1);
            }
        }
        if(preset==2)
        {
            if(i<3)
            {
                set_bateau(2,4);
            }
            if(i>=3)
            {   
                set_bateau(4,2);
            }

        }
        if(preset==3)
        {
            if(i<3)
            {
                set_bateau(1,3);
            }
            if((i>=3)&&(i<5))
            {
                set_bateau(3,2);
            }
            if(i>=5)
            {
                set_bateau(2,1);
            }
        }
    }
}




//fonction permettant de modfier le terrain
void Jeu_ordi::modif_case_detruit(const Bateau& B)
{
    map.modif_case_detruit(B);
}

void Jeu_ordi::modif_case_touche(const Attaque& atq)
{
    map.modif_case_touche(atq);
}

void Jeu_ordi::modif_case_attaque(const Attaque& atq)
{
    map.modif_case_tirer(atq);
}

//accesseurs
const Terrain& Jeu_ordi::get_terrain()const {return map;}
const Bateau& Jeu_ordi::get_bateau(int i)const {assert((unsigned int)i<ship.size()); return ship[i];}
Bateau& Jeu_ordi::get_bateau(int i) {return ship[i];}
unsigned int Jeu_ordi::get_nombre_bateau()const {return nombre_bateau;}

//mutateurs
void Jeu_ordi::set_nbr_bateau(unsigned int n)
{
    nombre_bateau = n;
}

void Jeu_ordi::action_ordi(Jeu_humain& JH)
{
    Attaque atqtempO(0,0);
    int id_bateau_touche=-1;
    bool est_toucheO;
    cout << "tour adverse " << endl;
    
    //cout<<"dans le tir precis"<<endl;
    ordi.liste_coord(JH.get_terrain());
    atqtempO.set_attaque(ordi.aleatoire_x,ordi.aleatoire_y);


    est_toucheO = false;

    for (unsigned int i = 0; i < JH.get_nombre_bateau() ; i++)
    {
        if(JH.get_bateau(i).touche(atqtempO))
        {
            id_bateau_touche = i;
            est_toucheO = true;
            break;
        }
    }
    
    /*cout<<"id_bateau_touche= "<<id_bateau_touche<<endl;
    cout<<"ship.size avant="<<ship.size()<<endl;
    */

    if (est_toucheO)
    {
        if(JH.bateau_detruit())
        {
            //cout<<"id_bateau detruit="<<id_bateau_touche<<endl;
            JH.modif_case_detruit(JH.get_bateau(id_bateau_touche));
            JH.enleve_bateau_vector(id_bateau_touche);
            cout << "l'ordi a tiré en : (" << atqtempO.get_coord_x() << "," << atqtempO.get_coord_y() << ")" << endl;
            cout<<"l'ordinateur à détruit un de vos bateau"<<endl;
        }
        else
        {
            ordi.mise_a_jour_cible_potentiel(JH.get_terrain());
            JH.modif_case_touche(atqtempO);
            cout << "l'ordi a tiré en : (" << atqtempO.get_coord_x() << "," << atqtempO.get_coord_y() << ")" << endl;
            cout << "bateau touché !" << endl;  
        }
            
    }
    else
    {
        JH.modif_case_attaque(atqtempO);
        cout << "l'ordi a tiré en : (" << atqtempO.get_coord_x() << "," << atqtempO.get_coord_y() << ")" << endl;
        cout << "bateau raté !" << endl;
    }

    //cout<<"ship.size apres="<<ship.size()<<endl;
}

bool Jeu_ordi::perdu()
{
    for(long unsigned int i = 0; i<ship.size(); i++)
    {
        if (ship[i].est_en_vie()){
            return false;
        }
    } 
    return true;
}

bool Jeu_ordi::bateau_detruit()
{
    //cout<<"bateau_detruit"<<endl;
    for (long unsigned int i = 0; i<ship.size();i++)
    {
        //cout<<i<<" "<<ship[i].est_en_vie()<<endl;
        if(ship[i].est_en_vie()==false)
        {
           return true;
        }
    }
    return false;
}

void Jeu_ordi::enleve_bateau_vector(int i)
{
    //cout<<"enleve_bateau_vector ship size avant="<<ship.size()<<endl;
    ship.erase(ship.begin()+i);
    nombre_bateau--;
    //cout<<"enleve_bateau_vector ship size apres="<<ship.size()<<endl;
    
}


void Jeu_ordi::rand_x_y()
{
    ordi.tir_simple();
    x = ordi.aleatoire_x;
    y = ordi.aleatoire_y;
}

Attaque Jeu_ordi::attaquer(){
    Attaque a(x,y);
    rand_x_y();
    a.set_attaque(x,y);
    return a;
}

bool Jeu_ordi::mauvais_placement(const Bateau& B)
{
    if(((B.get_pos_x()<0)
    ||(B.get_pos_x()>map.get_taille_terrain()-B.get_largeur())
    ||(B.get_pos_y()>map.get_taille_terrain()-1)
    ||(B.get_pos_y()<B.get_longueur()-1)))
    {
        return true;
    }
    for(unsigned int i = B.get_pos_x();i<B.get_pos_x()+B.get_largeur();i++)
    {
        for (unsigned int j = B.get_pos_y()-B.get_longueur()+1;j<=B.get_pos_y();j++)
        {
            if(map.get_case(i,j)==Terrain::OCCUPE)
            {
                return true;
            }
        }
    }
  
    return false;
}

void Jeu_ordi::affiche_vector()const
{
    cout << "bateaux de l'ordi : " << endl;
    for(long unsigned int i = 0; i< ship.size();i++)
    {
        cout<<"bateau numero "<<i<<" x:"<<ship[i].get_pos_x()<<" "<<"y:"<<ship[i].get_pos_y()<<endl;
    }
    cout << endl;
}

void Jeu_ordi::test_regression()
{
    Jeu_ordi test;
    Jeu_humain test_humain;
    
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

    test.set_bateau_preset(1);
    assert(test.perdu()==false);

    test.enleve_bateau_vector(1);           //On verifie si la fonctionnalité pour enlever le bateau est fonctionnel 
    assert(test.get_nombre_bateau()==3);

    Attaque test_atq(1,2);                  //On verifie si l'attaque est bien affecté a la donnée membre
    test.modif_case_touche(test_atq);       //On verifie si l'attaque (touché) est bien placé sur la carte
    assert(test.map.get_case(1,2)==Terrain::TOUCHE);

    Attaque test_atq2(15,18);               //On verifie si l'attaque passé est bien placé
    assert(test.ordi.mauvaise_attaque(15,18)==false);

    Attaque test_atq3(15,12);
    assert(test.ordi.mauvaise_attaque(test_atq3.get_coord_x(),test_atq3.get_coord_y())==true);

    test.modif_case_attaque(test_atq3);     //On verifie si l'attaque (tirer) est bien placé sur la carte
    assert(test.map.get_case(15,12)==Terrain::TIRER);

    Bateau test_bat1;
    test_bat1.set_coord(15,25);             //On verifie le positionnement d'un bateau
    assert(test.mauvais_placement(test_bat1)==true);
    
    test_bat1.set_coord(0,2);               //On verifie si le bateau est detruit aux bonnes coordonnées
    test.modif_case_detruit(test_bat1);
    assert(test.map.get_case(0,2)==Terrain::DETRUIT);
    assert(test.map.get_case(0,1)==Terrain::DETRUIT);

                                            //On verifie si les affectations des rand(), sont les bonnes
    test.rand_x_y();
    assert(test.ordi.mauvaise_attaque(test.x,test.y)==true);

    Attaque test_atq4; 
    test_atq4 = test.attaquer();
    assert((test.x==test_atq4.get_coord_x())&&(test.y==test_atq4.get_coord_y()));

    Jeu_ordi test_ordi;
    Bateau test_bat2;                       //On verifie si le bateau est mal placé
    test_bat2.set_largeur_longueur(1,2);
    test_bat2.set_coord(0,3);
    assert(test_ordi.mauvais_placement(test_bat2)==false);

    Jeu_ordi test2;

    test2.set_bateau(1,2);            //On verifie si la procédure update fonctionne correctement, en vérifiant les coordonnées du bateau placé
    assert(test2.map.get_case(test2.ship[0].get_pos_x(),test2.ship[0].get_pos_y())==Terrain::OCCUPE);
    assert(test2.map.get_case(test2.ship[0].get_pos_x(),test2.ship[0].get_pos_y()-1)==Terrain::OCCUPE);

    //On verifie si le preset auto affecte les bonnes largeurs et les bonnes longueurs aux différenst bateaux, et qu'ils positionnent les bateaux correctements
    cout<<"debut preset auto"<<endl;
    Jeu_ordi test4;
    test4.set_bateau_preset(3);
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
    cout<<"fin du test de regression pour jeu_ordi passe correctement"<<endl;
   
}