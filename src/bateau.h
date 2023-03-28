#ifndef _BATEAU_H
#define _BATEAU_H
#include <vector>
#include "attaque.h"

class Terrain;

class Bateau {

    public: 

    Bateau();
    Bateau(unsigned int x,unsigned int y);
    ~Bateau();

    void test_regression();
    bool est_en_vie();
    bool touche(const Attaque &a);
    
    //Mutateur
    void set_coord(unsigned int x,unsigned int y);
    void set_largeur_longueur(unsigned int lar, unsigned int lon);
    
    //Accesseur
    bool get_vie()const;
    unsigned int get_largeur()const;
    unsigned int get_longueur()const;
    unsigned int get_pos_x()const;
    unsigned int get_pos_y()const;
    
    

    private: 
        bool en_vie;            //booléen permet de savoir si le bateau est en vie
        int nombre_vie_restant; // nombre de vie pour le bateau
        unsigned int largeur;            // largeur du bateau
        unsigned int longueur;           // longueur du bateau
        unsigned int position[2];        // coordonees du bateau (x,y)
        
        
        //std::vector<bool> sauvegarde_degat; //tableau stockant les dégats avec des Booléen (abandonnés)
        //std::vector< vector<bool> > sauvegarde_degat; //[taille_tableau_sauvegarde];
};

#endif 