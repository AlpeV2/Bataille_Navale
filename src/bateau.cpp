#include<iostream>
#include<assert.h>
#include"bateau.h"
#include"terrain.h"

using namespace std;

Bateau::Bateau()
{
    en_vie=true;
    largeur=1;
    longueur=2;
    sauvegarde_degat.resize(largeur*longueur);
        position[0]=2;
        position[1]=1;
    for(long unsigned int i = 0;i<sauvegarde_degat.size();i++)
    {
        sauvegarde_degat[i]=true;   //true signifie qu'il est en vie
    }
    //cout<<"constructeur pour Bateau"<<endl;
}




Bateau::Bateau(int x,int y)
{
    en_vie=true;
    largeur=1;
    longueur=2;
    sauvegarde_degat.resize(largeur*longueur);
    if((x<0+longueur)||(x>16-longueur)||(y>16-largeur)||(y<0+largeur))
    {
        //std::cout<<"erreur de placement"<<std::endl;

    }
    else
    {
        position[0]=x;
        position[1]=y;
    }
    for(long unsigned int i = 0;i<sauvegarde_degat.size();i++)
    {
        sauvegarde_degat[i]=true;   //true signifie qu'il est en vie
    }
    //cout<<"constructeur pour Bateau"<<endl;
}

Bateau::~Bateau(){/*cout<<"destructeur pour Bateau"<<endl;*/}

bool Bateau::get_vie() const{return en_vie;}

int Bateau::get_largeur()const{return largeur;}
int Bateau::get_longueur()const{return longueur;}

int Bateau::get_pos_x()const{return position[0]; }
int Bateau::get_pos_y()const{return position[1]; }


void Bateau::set_coord(int x, int y)
{
    position[0]=x;
    position[1]=y;
}




void Bateau::touche(const Attaque &atq)//modif correctement 
{
    if((atq.coord[0]==get_pos_x())&&(atq.coord[1]==get_pos_y()))
    {
        for(long unsigned int i = 0;i<sauvegarde_degat.size();i++)
        {
            if(sauvegarde_degat[i]==true) 
            { 
                sauvegarde_degat[i]=false;
                break;
            }
        }
    }
}


bool Bateau::mauvais_placement(const Terrain &ter, int x, int y)
{
    bool local = false;
    
    if(((x<0+longueur)||(x>16-longueur)||(y>16-largeur)||(y<0+largeur)))
    {
        return local = true;
    }
    for(int i = get_pos_x();i<get_largeur()+get_pos_x();i++)
    {
        for(int j = get_pos_y();j>get_pos_y()-get_longueur();j--)
        {
            if(ter.get_case(i,j)==Terrain::OCCUPE) //1 correspond a occupe
            {
                //cout<<"condition"<<endl;
                return local = true;

            }
        }
    }
    return local;

}





bool Bateau::est_en_vie() 
{
    int compteur_vie = sauvegarde_degat.size();
    for (long unsigned int i=0; i<sauvegarde_degat.size();i++)
    {
        if (sauvegarde_degat[i]== false)
        {
            compteur_vie = compteur_vie - 1;

        }
    }
    if (compteur_vie !=0)
    {
        return true;
    } 
    else 
    {
        return false;
    }
}

void Bateau::test_regression()
{
    Bateau test1_bateau(5,6);
    assert(test1_bateau.est_en_vie()==1);
    assert(test1_bateau.get_longueur()==2);
    assert(test1_bateau.get_largeur()==1);
    assert(test1_bateau.get_pos_x()==5);
    assert(test1_bateau.get_pos_y()==6);

    Bateau test2_bateau(14,2);
    assert(test2_bateau.est_en_vie()==1);
    assert(test2_bateau.get_longueur()==2);
    assert(test2_bateau.get_largeur()==1);
    assert(test2_bateau.get_pos_x()==14);
    assert(test2_bateau.get_pos_y()==2);

    Terrain test_terrain;
    Bateau test3_bateau;
    assert(test3_bateau.mauvais_placement(test_terrain,17,4)==true);
    Bateau test4_bateau;
    assert(test4_bateau.mauvais_placement(test_terrain,4,17)==true);
    Bateau test5_bateau(7,8);
    Bateau test6_bateau(7,7);
    test_terrain.modif_case_bateau(test5_bateau);
    assert((test_terrain.get_case(7,8)==Terrain::OCCUPE)&&(test_terrain.get_case(7,7)==Terrain::OCCUPE));
    assert((test6_bateau.mauvais_placement(test_terrain,7,7))==true); 
    cout<<"fin du test de regression pour bateau passe correctement"<<endl;
}