#include<iostream>
#include"bateau.h"

Bateau::Bateau(int x,int y)
{
    en_vie=true;
    largeur=1;
    longueur=2;
    taille_tableau_sauvegarde = largeur * longueur;
    if((x<0)||(x>15)||(y>15)||(y<2))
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


//void Bateau::touche(const Attaque &atq)
//{}



/*bool Bateau::est_en_vie() 
{

}*/