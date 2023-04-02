#include "terrain.h"
#include "attaque.h"
#include "bateau.h"
#include <iostream>
#include <assert.h>

using namespace std ;

//Constructeur par defaut de la classe Terrain
Terrain::Terrain()
{
    taille_terrain = 16;
    Tableau2D = new CaseEtat* [taille_terrain];
    for(unsigned int i=0;i<taille_terrain;i++)
        Tableau2D[i] = new CaseEtat [taille_terrain];
    for (unsigned int i=0 ; i<taille_terrain ; i++)
    {
        for (unsigned int j=0 ; j<taille_terrain ; j++){
            Tableau2D[i][j] = VIDE;
        }
    }
}

//Destructeur de la classe Terrain
Terrain::~Terrain(){
    for(unsigned int i=0;i<taille_terrain;i++)
        delete [] Tableau2D[i];
    delete [] Tableau2D;

    //cout<<"destructeur terrain"<<endl;
}

//Permet de modifier la case du terrain en plaçant un bateau
void Terrain::modif_case_bateau (const Bateau &bat) 
{

    for(unsigned int i = bat.get_pos_x();i<bat.get_pos_x()+bat.get_largeur();i++)
    {
        for (unsigned int j = bat.get_pos_y()-bat.get_longueur()+1;j<=bat.get_pos_y();j++)
        {
            Tableau2D[i][j]=OCCUPE;
        }
    }

    /*if(bat.get_pos_y()==bat.get_longueur()-1)
    {
        for (unsigned int i = 0;i<=bat.get_pos_y();i++)
        {
            for(unsigned int j = bat.get_pos_x();j<bat.get_largeur()+bat.get_pos_x();j++)
            {
                Tableau2D[j][bat.get_pos_y()-i]=OCCUPE;
            }
        }
         
     
    }
    else
    {
        for(unsigned int i = bat.get_pos_x();i<bat.get_largeur()+bat.get_pos_x();i++)
        {
            for(unsigned int j = bat.get_pos_y();j>bat.get_pos_y()-bat.get_longueur();j--)
            {
                Tableau2D[i][j]=OCCUPE;
            }
        }
    }
*/
}
//Permet de modifier la case du terrain en plaçant un tir
void Terrain::modif_case_attaque (const Attaque &att){
    Tableau2D[att.get_coord_x()][att.get_coord_y()] = TIRER;
}


void Terrain::modif_case_touche(const Attaque &atq)
{
    Tableau2D[atq.get_coord_x()][atq.get_coord_y()] = TOUCHE;

}

void Terrain::modif_case_detruit(Bateau &bat)
{
    if(bat.est_en_vie()==false)
    {
        for(unsigned int i = bat.get_pos_x();i<bat.get_pos_x()+bat.get_largeur();i++)
        {
            for (unsigned int j = bat.get_pos_y()-bat.get_longueur()+1;j<=bat.get_pos_y();j++)
            {
                Tableau2D[i][j]=DETRUIT;
            }
        }



        /*
        if(bat.get_pos_y()==bat.get_longueur()-1)
        {
            Tableau2D[bat.get_pos_x()][bat.get_pos_y()]=DETRUIT;
            Tableau2D[bat.get_pos_x()][bat.get_longueur()-bat.get_longueur()]=DETRUIT;
        }
        else
        {
            for(unsigned int i = bat.get_pos_x();i<bat.get_largeur()+bat.get_pos_x();i++)
            {
                for(unsigned int j = bat.get_pos_y();j>bat.get_pos_y()-bat.get_longueur();j--)
                {
                    Tableau2D[i][j]=DETRUIT;
                }
            }
        }
        */
    }
}



//Permet d'afficher le terrain
void Terrain::affichage_terrain()
{  
            //cout<<"debut de l'appelle"<<endl;
            

    for (unsigned int i= taille_terrain -1 ; i >0 ; i--) //{cout<<i<<" ";}
    {  
        if(i<10)
        {
            cout<<i<<"  ";
        }
        else
        {
            cout<<i<<" ";
        }
        
        for ( unsigned int j= 0; j < taille_terrain ; j++) //{cout<<j<<" ";}
        {
            if(Tableau2D[j][i] == Terrain::TIRER) 
            {
                cout<<"X   ";
            }
            if(Tableau2D[j][i]  == Terrain::OCCUPE) 
            {
                cout<<"O   ";
            }
            if(Tableau2D[j][i]  == Terrain::VIDE)
            {
                cout<<"~   ";
            }
            if(Tableau2D[j][i] == Terrain::TOUCHE)
            {
                cout<<"/   ";
            }
            if(Tableau2D[j][i] == Terrain::DETRUIT)
            {
                cout<<"%   ";
            }           
        }

            cout<<endl;
            if(i==1)
        {

             cout<<0<<"  ";

            for(unsigned int j=0 ; j<taille_terrain ; j++) 
            {
            if(Tableau2D[j][0] == Terrain::TIRER) 
            {
                cout<<"X   ";
            }
            if(Tableau2D[j][0] == Terrain::OCCUPE) 
            {
                cout<<"O   ";
            }
            if(Tableau2D[j][0] == Terrain::VIDE)
            {
                
                cout<<"~   ";
            
            }
            if(Tableau2D[j][0] == Terrain::TOUCHE)
            {
                cout<<"/   ";
            }
            if(Tableau2D[j][i] == Terrain::DETRUIT)
            {
                cout<<"%   ";
            }

            }
            cout<<endl;
        }  

       
        
    }
        
        

    
 
    for (unsigned int i =0 ; i<taille_terrain ; i++)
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

void Terrain::affichage_terrain_ordi()
{  
            //cout<<"debut de l'appelle"<<endl;
            

    for (unsigned int i= taille_terrain -1 ; i >0 ; i--) //{cout<<i<<" ";}
    {  
        if(i<10)
        {
            cout<<i<<"  ";
        }
        else
        {
            cout<<i<<" ";
        }
        
        for ( unsigned int j= 0; j < taille_terrain ; j++) //{cout<<j<<" ";}
        {
            if(Tableau2D[j][i] == Terrain::TIRER) 
            {
                cout<<"X   ";
            }
            if(Tableau2D[j][i]  == Terrain::OCCUPE) 
            {
                cout<<"O   ";
            }
            if(Tableau2D[j][i]  == Terrain::VIDE)
            {
                cout<<"~   ";
            }
            if(Tableau2D[j][i] == Terrain::TOUCHE)
            {
                cout<<"/   ";
            }
            if(Tableau2D[j][i] == Terrain::DETRUIT)
            {
                cout<<"%   ";
            }           
        }

            cout<<endl;
            if(i==1)
        {

             cout<<0<<"  ";

            for(unsigned int j=0 ; j<taille_terrain ; j++) 
            {
            if(Tableau2D[j][0] == Terrain::TIRER) 
            {
                cout<<"X   ";
            }
            if(Tableau2D[j][0] == Terrain::OCCUPE) 
            {
                cout<<"O   ";
            }
            if(Tableau2D[j][0] == Terrain::VIDE)
            {
                
                cout<<"~   ";
            
            }
            if(Tableau2D[j][0] == Terrain::TOUCHE)
            {
                cout<<"/   ";
            }
            if(Tableau2D[j][i] == Terrain::DETRUIT)
            {
                cout<<"%   ";
            }

            }
            cout<<endl;
        }  

       
        
    }
        
        

    
 
    for (unsigned int i =0 ; i<taille_terrain ; i++)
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


void Terrain::test_regression()
{
    Terrain test_terrain;       //Declaration d'un terrain test, de 2 bateaux test et d'une attaque, permettant de verifier les differentes focntionnalites
    Bateau test_bateau(4,5);
    Bateau test_bateau1(6,5);
    Attaque test_attaque(4,4);
    Attaque test_attaque2(1,1);
    Attaque test_attaque3(0,0);
    Bateau test_bateau2(1,1);
    Bateau test_bateau3(0,1);
    
    for(unsigned int i= 0 ;i<test_terrain.taille_terrain;i++) //On verifie si le terrain est bien initailisé en case VIDE
    {
        for (unsigned int j= 0 ;j<test_terrain.taille_terrain;j++)
        {
            assert(test_terrain.Tableau2D[i][j]==VIDE);
        }
    }

    test_terrain.modif_case_bateau(test_bateau); //On verifie si la case a bien été modifie en OCCUPE pour le bateau (et aux bonnes coordonnees)
    assert((test_terrain.Tableau2D[4][5]==OCCUPE)&&(test_terrain.Tableau2D[4][4]==OCCUPE));

    test_terrain.modif_case_bateau(test_bateau1);
    assert((test_terrain.Tableau2D[6][5]==OCCUPE)&&(test_terrain.Tableau2D[6][4]==OCCUPE)&&(test_terrain.Tableau2D[6][7]==VIDE));;
  
    for(unsigned int i=0;i<test_terrain.taille_terrain;i++) //On verife si le terrain est bien attaquable
    {
        for(unsigned int j=0;j<test_terrain.taille_terrain;j++)
        {
            assert((test_terrain.attaquable_terrain(i,j)== true));
        }
    }

    test_terrain.modif_case_attaque(test_attaque); //On verifie si la case a bien été modifie en TIRER
    assert(test_terrain.Tableau2D[4][4]==TIRER);
    test_terrain.modif_case_touche(test_attaque);
    assert(test_terrain.Tableau2D[4][4]==TOUCHE);

    test_terrain.modif_case_bateau(test_bateau2);
    test_terrain.modif_case_bateau(test_bateau3);
    test_terrain.modif_case_attaque(test_attaque2);
    test_terrain.modif_case_attaque(test_attaque3);

    test_terrain.modif_case_touche(test_attaque2);
    test_terrain.modif_case_touche(test_attaque3);
    test_terrain.affichage_terrain();
    

    cout<<"fin du test de regression pour terrain passe correctement"<<endl;
}