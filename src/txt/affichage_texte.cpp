#include "affichage_texte.h"
#include<iostream>

using namespace std;

//constructeur de la classe affichage texte
Affichage_texte::Affichage_texte(const Terrain& map, bool joueur)
{
        if(joueur)
        {
            cout << "Terrain du joueur : " << endl;
        }
        else
        {
            cout << "Terrain de l'ordinateur : " << endl;
        }
        afficher_map(map,joueur);
}

//procédure qui permet l'affichage en mode texte
void Affichage_texte::afficher_map(const Terrain& map, bool joueur)
{  
    unsigned int taille_map = map.get_taille_terrain();
    for (unsigned int i = taille_map; i>0 ; i--)
    {  
        if(i-1<10)
        {
            cout<<i-1<<"  ";
        }
        else
        {
            cout<<i-1<<" ";
        }
        
        for (unsigned int j= 0; j < taille_map; j++)
        {
            if(map.get_case(j,i-1) == Terrain::TIRER) 
            {
                cout<<"X   ";
            }
            if(map.get_case(j,i-1)  == Terrain::OCCUPE) 
            {
                if(joueur)
                {
                    cout<<"O   ";
                }
                else
                {
                    cout<<"~   ";
                }
            }
            if(map.get_case(j,i-1)  == Terrain::VIDE)
            {
                cout<<"~   ";
            }
            if(map.get_case(j,i-1) == Terrain::TOUCHE)
            {
                cout<<"/   ";
            }
            if(map.get_case(j,i-1) == Terrain::DETRUIT)
            {
                cout<<"%   ";
            }           
        }
        cout<<endl;

    }
    
    for (unsigned int i =0 ; i<taille_map ; i++)
    { 
         if(i<10)
        {
            cout<<"   "<<i;
        }
        else
        {
            cout<<"  "<<i;
        }
        
    }

    cout<<endl;
}

