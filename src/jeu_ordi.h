#ifndef JEU_ORDI_H
#define JEU_ORDI_H

#include "ordinateur.h"
#include "terrain.h"
#include "bateau.h"

class Attaque;

class Jeu_ordi{

private :
    Ordinateur ordi;
    
    unsigned int x;
    unsigned int y;
    unsigned int nombre_bateau;


public :
    std::vector<Bateau> ship;
    Terrain map;
    Jeu_ordi();
    ~Jeu_ordi();
    unsigned int get_nombre_bateau()const;
    bool bateau_detruit();
    void bateau_modif_detruit();
    bool perdu();
    void rand_x_y();
    Attaque attaquer();
    bool mauvais_placement(const Bateau& B);
    void affiche_vector()const;
    void test_regression();
};



#endif