#include<iostream>
#include<assert.h>
#include"bateau.h"
#include"terrain.h"

using namespace std;

//Constructeur par defaut du bateau
Bateau::Bateau()
{
    en_vie=true;                                //bateau en vie
    largeur=1;                                  //largeur du bateau 
    longueur=2;                                 //longueur du bateau 
    position[0]=0;                              //coordonnee par defaut en x 
    position[1]=1;                              //coordonnee par defaut en y
    nombre_vie_restant = largeur * longueur ;   //nombre de vie dépend de la taille du bateau
}



//Constructeur du bateau avec coordonnées
Bateau::Bateau(unsigned int x,unsigned int y)
{
    en_vie=true;            //bateau en vie 
    largeur=1;              //largeur du bateau
    longueur=2;             //longueur du bateau
    position[0]=x;          //coordonnee donnee par x            
    position[1]=y;          // 
    nombre_vie_restant = largeur * longueur;
}

Bateau::~Bateau(){}

//Permet de recuperer l'état de vie du bateau
bool Bateau::get_vie() const{return en_vie;}

//Permet de recuperer la longueur et la largeur du bateau
unsigned int Bateau::get_largeur()const{return largeur;}
unsigned int Bateau::get_longueur()const{return longueur;}

//Permet de recuperer les coordonnées du bateau
unsigned int Bateau::get_pos_x()const{return position[0]; }
unsigned int Bateau::get_pos_y()const{return position[1]; }

//Permet de modifier les coordonnées du bateau
void Bateau::set_coord(unsigned int x,unsigned int y)
{
    position[0]=x;
    position[1]=y;
}

//Permet de modifier la largeur et la longueur du bateau
void Bateau::set_largeur_longueur(unsigned int lar, unsigned int lon)
{
    largeur = lar;
    longueur = lon;
    nombre_vie_restant = largeur * longueur;
}


// permet de savoir si le bateau est touché, et modifie son état de santé
bool Bateau::touche(const Attaque &atq)
{

    for(unsigned int i = get_pos_x();i<get_pos_x()+get_largeur();i++)
    {
        for (unsigned int j = get_pos_y()-get_longueur()+1;j<=get_pos_y();j++)
        {
            if((atq.get_coord_x()==i)&&(atq.get_coord_y()==j))
                {
                    nombre_vie_restant--;
                    cout << "nombre de vie restant : " << nombre_vie_restant << endl;
                    return true;           
                }
        }
    }
   /*for (unsigned int i=get_pos_x();i<=get_pos_x();i++)
   {
        for (unsigned int j= get_pos_y()-get_largeur();j<get_longueur();j++)
        {
            if((atq.get_coord_x()==i)&&(atq.get_coord_y()==j))
                {
                    
                    nombre_vie_restant--;
                    return true;           
                }
        }
   }
   for(unsigned int i =get_pos_x();i<get_largeur()+get_pos_x();i++)
        {
            for(unsigned int j = get_pos_y();j>get_pos_y()-get_longueur();j--)
                {
                    if((atq.get_coord_x()==i)&&(atq.get_coord_y()==j))
                    {
                        
                        nombre_vie_restant--;
                        return true;           
                    }
                }
        }*/
    return false;
}

// permet de savoir si le bateau est toujours en vie 
bool Bateau::est_en_vie() 
{
    //cout<<"bateau_en_vie"<<nombre_vie_restant<<endl;
    if(nombre_vie_restant!=0)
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
    Bateau test1_bateau(5,6);                       //Declaration de plusieurs bateau test, on verifie leurs coordonnées si elles correspondent
    assert(test1_bateau.est_en_vie()==1);           // On verifie les positions et coordonnees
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

    Terrain test_terrain;                            // Declaration d'un terrain test et de 2 attaques pour tester les 2 fonctions     
    Attaque test_atq(7,8);
    Attaque test_atq2(7,7);
    Bateau test3_bateau;
    Bateau test4_bateau;
    Bateau test5_bateau(7,8);
    Bateau test6_bateau(7,7);
    test_terrain.modif_case_bateau(test5_bateau);   //On verifie si le terrain modifie correctement selon la position du bateau
    assert((test_terrain.get_case(7,8)==Terrain::OCCUPE)&&(test_terrain.get_case(7,7)==Terrain::OCCUPE)); 

    test5_bateau.touche(test_atq);                  //On verifie si le bateau à reçu l'attaque, et on regarde s'il est toujours en vie
    if(test5_bateau.est_en_vie())
    {
        cout<<"vie de bateau5_test = "<<test5_bateau.nombre_vie_restant<<endl;
    }
    else
    {
        cout<<"bateau5_test mort"<<endl;
    }
    test5_bateau.touche(test_atq2);
    if(test5_bateau.est_en_vie())
    {
        cout<<"vie de bateau5_test = "<<test5_bateau.nombre_vie_restant<<endl;
    }
    else
    {
        cout<<"bateau5_test mort"<<endl;
    }

    cout<<"fin du test de regression pour bateau passe correctement"<<endl;
}