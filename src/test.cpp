#include <iostream>
#include "attaque.h"
#include "bateau.h"
#include "jeu_humain.h"
#include "jeu_ordi.h"
#include "ordinateur.h"
#include "terrain.h"
#include <stdlib.h>
#include <time.h>

using namespace std ;


int main (void)
{
    srand(time(NULL));
    cout << "début du main " << endl;
    Bateau test_bateau;
    Terrain test_terrain;
    Attaque test_attaque(5,6);
    Ordinateur test_ordinateur;
    //Jeu_humain test_humain;
    //test_humain.affiche_vector();
    //test_humain.test_regression();
    //Jeu_ordi test_ordi;
    
int val_utilisateur;
cout<<"voulez faire le test de regressions de Terrain = 1, Pour bateau = 2, Pour Attaque = 3, Pour Ordinateur = 4, Pour les tous = 5, Pour quitter = 6"<<endl;
cin>>val_utilisateur;    
    do{
    if(val_utilisateur==1 || val_utilisateur==5){test_terrain.test_regression();}
    if(val_utilisateur==2 || val_utilisateur==5){test_bateau.test_regression();}
    if(val_utilisateur==3 || val_utilisateur==5){test_attaque.test_regression();}
    if(val_utilisateur==4 || val_utilisateur==5){test_ordinateur.test_regression();}
    val_utilisateur=6;
    }while(val_utilisateur!=6);

    return 0;
}