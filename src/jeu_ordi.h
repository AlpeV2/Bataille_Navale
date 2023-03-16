#ifndef JEU_ORDI_H
#define JEU_ORDI_H

#include "ordinateur.h"
#include "terrain.h"
#include "bateau.h"

class Attaque;

class Jeu_ordi{

private :
    Ordinateur ordi;
    Terrain map;
    int x;
    int y;
    std::vector<Bateau> ship;
    int nombre_bateau;
    bool pret;
    bool fin_tour;
    bool fin_jeu;

public :
    Jeu_ordi();
    ~Jeu_ordi();
    void perdu();
    void tour_fini(const Attaque &atq);
    void rand_x_y();
    Attaque attaquer();
    bool mauvais_placement(const Bateau& B,int i);
};



#endif