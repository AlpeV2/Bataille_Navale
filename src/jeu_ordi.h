#ifndef JEU_ORDI_H
#define JEU_ORDI_H

#include "ordinateur.h"
#include "terrain.h"
#include "bateau.h"

class Jeu_ordi{

private :
    ordinateur ordi;
    Terrain map;
    int x;
    int y;
    std::vector<Bateau> ship;
    bool pret;
    bool fin_tour;
    bool fin_jeu;

public :
    jeu_ordi();
    ~jeu_ordi();
    void perdu();
    void tour_fini(const Attaque &atq);
    void bateau_alea();
};



#endif