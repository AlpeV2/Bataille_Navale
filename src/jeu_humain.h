#ifndef JEU_HUMAIN_H
#define JEU_HUMAIN_H

#include "ordinateur.h"
#include "terrain.h"
#include "bateau.h"

class Attaque;

class Jeu_humain{

private :
    Terrain map;
    int x;
    int y;
    std::vector<Bateau> ship;
    int nombre_bateau;
    bool pret;
    bool peut_positionner;
    bool fin_tour;
    bool fin_jeu;

public :
    Jeu_humain();
    ~Jeu_humain();
    void perdu();
    void tour_fini(const Attaque &atq);
    Attaque attaquer();
    bool mauvais_placement(const Bateau& B);
    void test_regression();
    void affiche_vector()const;

    
};



#endif