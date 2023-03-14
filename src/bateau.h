#ifndef _BATEAU_H
#define _BATEAU_H
#include <vector>
#include "attaque.h"

class Terrain;

class Bateau {

    public: 

    Bateau();
    Bateau(int x,int y);
    ~Bateau();

    void test_regression();
    bool est_en_vie();
    void touche(const Attaque &a);
    bool mauvais_placement(const Terrain &ter, int x, int y);
    void set_coord(int x, int y);

    
    bool get_vie()const;
    int get_largeur()const;
    int get_longueur()const;
    int get_pos_x()const;
    int get_pos_y()const;
    

    private: 
        bool en_vie;
        int largeur;
        int longueur;
        int position[2]; 
        std::vector<bool> sauvegarde_degat;
        //std::vector< vector<bool> > sauvegarde_degat; //[taille_tableau_sauvegarde];
};

#endif 