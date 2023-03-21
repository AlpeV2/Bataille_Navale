#include<iostream>
#include "terrain.h"
#include "affichage.h"
#include "bateau.h"
#include "attaque.h"


using namespace std;


void Affichage::affichage_jeu(const Terrain &ter)
{  
            cout<<"debut de l'appelle"<<endl;
            

    for (unsigned int i= ter.get_taille_terrain() -1 ; i >0 ; i--) //{cout<<i<<" ";}
    {  
        if(i<10)
        {
            cout<<i<<"  ";
        }
        else
        {
            cout<<i<<" ";
        }
        
        for ( unsigned int j= 0; j < ter.get_taille_terrain() ; j++) //{cout<<j<<" ";}
        {
            if(ter.get_case(j,i) == Terrain::TIRER) 
            {
                cout<<"X   ";
            }
            if(ter.get_case(j,i) == Terrain::OCCUPE) 
            {
                cout<<"O   ";
            }
            if(ter.get_case(j,i) == Terrain::VIDE)
            {
                cout<<"~   ";
            }
            if(ter.get_case(i,j) == Terrain::TOUCHE)
            {
                cout<<"/   ";
            }
           
        }

            cout<<endl;
            if(i==1)
        {

             cout<<0<<"  ";

            for(unsigned int j=0 ; j<ter.get_taille_terrain() ; j++) 
            {
            if(ter.get_case(j,0) == Terrain::TIRER) 
            {
                cout<<"X   ";
            }
            if(ter.get_case(j,0) == Terrain::OCCUPE) 
            {
                cout<<"O   ";
            }
            if(ter.get_case(j,0) == Terrain::VIDE)
            {
                
                cout<<"~   ";
            
            }
            if(ter.get_case(j,0) == Terrain::TOUCHE)
            {
                cout<<"/   ";
            }

            }
            cout<<endl;
        }  

       
        
    }
        
        

    
 
    for (unsigned int i =0 ; i<ter.get_taille_terrain() ; i++)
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


}
    void Affichage::test()
    
    {  
        Bateau B(4,5);
        Bateau B1(8,3);
        Bateau B2(0,15);
        Attaque A(0,0);
        Affichage test1;
        Terrain testT;
        test1.affichage_jeu(testT);
        testT.modif_case_bateau(B);
        testT.modif_case_bateau(B1);
        testT.modif_case_bateau(B2);
        testT.modif_case_attaque(A);
        test1.affichage_jeu(testT);
        

    }





