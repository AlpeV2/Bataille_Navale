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
    std::vector<Bateau> ship;
    unsigned int nombre_bateau;


public :
    Terrain map;
    Jeu_ordi(bool pour_lancer);
    ~Jeu_ordi();
    bool perdu();
    bool tour_fini(const Attaque &atq);
    void rand_x_y();
    Attaque attaquer();
    bool mauvais_placement(const Bateau& B);
    void affiche_vector()const;
    void test_regression();
};



#endif