#include "jeu_humain.h"
#include "jeu_ordi.h"
#include "attaque.h"
#include <iostream>
#include <assert.h>
#include <string.h>
#include <stdlib.h>

using namespace std;

Jeu_humain::Jeu_humain()
{   
    string choix_placement;
    string strx;
    string stry;
    
    cout<<"choix placement : 'oui' autre chose sinon "<<endl;
    getline(cin, choix_placement);
   
    nombre_bateau = 6;
    Bateau B;
    if(choix_placement == "oui")
    {   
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
                if(i<nombre_bateau/3)
                {
                    B.set_largeur_longueur(1,4);
                }
                else if (i<2*(nombre_bateau/3))
                {
                    B.set_largeur_longueur(4,4);
                }
                else
                {
                    B.set_largeur_longueur(3,1);   
                }
            }
        while(mauvais_placement(B)||(strx != "0" && x == 0)||(stry != "0" && y == 0));
        map.modif_case_bateau(B);
        ship.push_back(B);
        }
    //affiche_vector();
    }
    else
    {
        for (unsigned int i=0;i<nombre_bateau;i++)
        {
            do
            {
                rand_x_y();
                B.set_coord(x,y);
                if(i<nombre_bateau/3)
                {
                    B.set_largeur_longueur(1,4);
                }
                else if (i<2*(nombre_bateau/3))
                {
                    B.set_largeur_longueur(4,4);
                }
                else
                {
                    B.set_largeur_longueur(3,1);   
                }
                }while(mauvais_placement(B));
            map.modif_case_bateau(B);
            ship.push_back(B);
        }
    }

}

Jeu_humain::~Jeu_humain(){}

void Jeu_humain::rand_x_y()
{
    x = rand()%16;
    y = rand()%16;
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
    map.modif_case_attaque(atq);
}

//accesseurs
const Terrain& Jeu_humain::get_terrain()const {return map;}
const Bateau& Jeu_humain::get_bateau(int i)const {return ship[i];}
Bateau& Jeu_humain::get_bateau(int i) {return ship[i];}
unsigned int Jeu_humain::get_nombre_bateau()const{return nombre_bateau;}


void Jeu_humain::action_humain(Jeu_ordi &JO)
{
    cout << "votre tour " << endl;
    Attaque atqtempH(0,0);
    bool est_toucheH;
    int id_bateau_touche=-1;

    do 
    {
        atqtempH = attaquer();

    }while(!atqtempH.attaquable(JO.get_terrain()));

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

void Jeu_humain::enleve_bateau_vector(int i)
{
    ship.erase(ship.begin()+i);
}


Attaque Jeu_humain::attaquer(){
    string strx;
    string stry;
    Attaque a(x,y);
    do{
    cout << "entrer coordonnee x de l'attaque " << endl;
    getline(cin, strx);
    x = atoi(strx.c_str());
    cout << "entrer coordonnee y de l'attaque " << endl;
    getline(cin, stry);
    y = atoi(stry.c_str());
    }while((x<0)||(x>15)||(y<0)||(y>15)||(strx != "0" && x == 0)||(stry != "0" && y == 0)); 
    a.set_attaque(x,y);
    return a;
}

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

void Jeu_humain::affiche_vector()const
{
    cout << "bateaux du joueur : " << endl;
    for(long unsigned int i = 0; i< ship.size();i++)
    {
        cout<<"bateau numero "<<i<<" x:"<<ship[i].get_pos_x()<<" "<<"y:"<<ship[i].get_pos_y()<<endl;
    }
    cout << endl;
}






void Jeu_humain::test_regression()
{
    char skip;
    cout<<"debut test de regression pour jeu_humain, passez l'etape de selection manuelle = S"<<endl;
    cin>> skip;
    if(skip!='S')
    {
        Jeu_humain test_humain;
        if(test_humain.perdu())
        {
            cout<<"vous êtes mort"<<endl;
        }
        else
        {
            cout<<"toujours en vie"<<endl;
        }
        test_humain.map.modif_case_attaque(test_humain.attaquer());
        cout<<"affichage du terrain local pour le jeu huamin"<<endl;
    }
    
    Bateau test1_bateau(4,2);
    assert((mauvais_placement(test1_bateau))==false);
    map.modif_case_bateau(test1_bateau);

    Bateau test2_bateau(4,2);
    assert((mauvais_placement(test2_bateau))==true);

    Bateau test3_bateau(8,2);
    assert((mauvais_placement(test3_bateau))==false);
    
    Bateau test4_bateau(4,3);
    assert((mauvais_placement(test1_bateau))==true);

    cout<<"fin du test de regression de Jeu_humain passe correctement"<<endl;
}