#ifndef _BATEAU_H
#define _BATEAU_H
#include <vector>
#include "attaque.h"

class Bateau {

    public: 

    Bateau(int x,int y);
    ~Bateau();

    bool est_en_vie();

    void touche(const Attaque &a); 

    bool get_vie()const;
    int get_largeur()const;
    int get_longueur()const;
    int get_pos_x()const;
    int get_pos_y()const;
    

    private: 
        bool en_vie;
        int largeur;
        int longueur;
        //int taille_tableau_sauvegarde;
        int position[2]; // = new int [2];
        std::vector<bool> sauvegarde_degat; //[taille_tableau_sauvegarde];
        //std::vector< vector<bool> > sauvegarde_degat; //[taille_tableau_sauvegarde];
};

#endif 