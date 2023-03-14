#include<iostream>
#include"bateau.h"

Bateau::Bateau(int x,int y)
{
    en_vie=true;
    largeur=1;
    longueur=2;
    taille_tableau_sauvegarde = largeur * longueur;
    if((x<0)||(x>16-longueur)||(y>16-largeur)||(y<0))
    {
        std::cout<<"erreur de placement"<<std::endl;
    }
    else
    {
        position[0]=x;
        position[1]=y;
    }
    for(int i = 0;i<taille_tableau_sauvegarde;i++)
    {
        sauvegarde_degat[i]=true;   //true signifie qu'il est en vie
    }
}

Bateau::~Bateau(){
    delete [] position;
    delete [] sauvegarde_degat;
}

bool Bateau::get_vie() const{return en_vie;}

int Bateau::get_largeur()const{return largeur;}
int Bateau::get_longueur()const{return longueur;}

int Bateau::get_pos_x()const{return position[0]; }
int Bateau::get_pos_y()const{return position[1]; }


void Bateau::touche(const Attaque &atq)
{
    if((atq.coord[0]==get_pos_x())&&(atq.coord[1]==get_pos_y()))
    {
        for(int i = 0;i<taille_tableau_sauvegarde;i++)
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
    int compteur_vie = taille_tableau_sauvegarde;
    for (int i=0; i<taille_tableau_sauvegarde;i++)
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