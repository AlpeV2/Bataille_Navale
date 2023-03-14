#include<iostream>
#include"bateau.h"

using namespace std;

Bateau::Bateau(int x,int y)
{
    en_vie=true;
    largeur=1;
    longueur=2;
    sauvegarde_degat.resize(largeur*longueur);
    if((x<0)||(x>16-longueur)||(y>16-largeur)||(y<0))
    {
        std::cout<<"erreur de placement"<<std::endl;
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
}

Bateau::~Bateau(){}

bool Bateau::get_vie() const{return en_vie;}

int Bateau::get_largeur()const{return largeur;}
int Bateau::get_longueur()const{return longueur;}

int Bateau::get_pos_x()const{return position[0]; }
int Bateau::get_pos_y()const{return position[1]; }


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