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
    for (unsigned int i= map.get_taille_terrain() -1 ; i >0 ; i--)
    {  
        if(i<10)
        {
            cout<<i<<"  ";
        }
        else
        {
            cout<<i<<" ";
        }
        
        for ( unsigned int j= 0; j < map.get_taille_terrain(); j++)
        {
            if(map.get_case(j,i) == Terrain::TIRER) 
            {
                cout<<"X   ";
            }
            if(map.get_case(j,i)  == Terrain::OCCUPE) 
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
            if(map.get_case(j,i)  == Terrain::VIDE)
            {
                cout<<"~   ";
            }
            if(map.get_case(j,i) == Terrain::TOUCHE)
            {
                cout<<"/   ";
            }
            if(map.get_case(j,i) == Terrain::DETRUIT)
            {
                cout<<"%   ";
            }           
        }

            cout<<endl;
            if(i==1)
        {

             cout<<0<<"  ";

            for(unsigned int j=0 ; j< map.get_taille_terrain(); j++) 
            {
            if(map.get_case(j,0) == Terrain::TIRER) 
            {
                cout<<"X   ";
            }
            if(map.get_case(j,0) == Terrain::OCCUPE) 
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
            if(map.get_case(j,0) == Terrain::VIDE)
            {
                
                cout<<"~   ";
            
            }
            if(map.get_case(j,0) == Terrain::TOUCHE)
            {
                cout<<"/   ";
            }
            if(map.get_case(j,i) == Terrain::DETRUIT)
            {
                cout<<"%   ";
            }

            }
            cout<<endl;
        }  

    }
    
    for (unsigned int i =0 ; i<map.get_taille_terrain() ; i++)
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

