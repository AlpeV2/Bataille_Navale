#ifndef _BATEAU_H
#define _BATEAU_H

class Bateau {

    public: 

    Bateau(int x,int y);

    bool est_en_vie();

    //void touche(const Attaque &a); 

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
        int position[2];
        bool *sauvegarde_degat;


};

#endif 