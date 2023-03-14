#ifndef _BATEAU_H
#define _BATEAU_H
#include "attaque.h"

class Bateau {

    public: 

    Bateau(int x,int y);
    ~Bateau();

    bool est_en_vie();

    void touche(const Attaque &atq); 

    bool get_vie()const;
    int get_largeur()const;
    int get_longueur()const;
    int get_pos_x()const;
    int get_pos_y()const;
    

    private: 
        bool en_vie;
        int largeur;
        int longueur;
        int taille_tableau_sauvegarde;
        int *position = new int [2];
        bool *sauvegarde_degat = new bool[taille_tableau_sauvegarde];
};

#endif 