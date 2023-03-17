#ifndef JEU_HUMAIN_H
#define JEU_HUMAIN_H

#include "ordinateur.h"
#include "terrain.h"
#include "bateau.h"

class Attaque;

class Jeu_humain{

private :
    
    unsigned int x;
    unsigned int y;
    std::vector<Bateau> ship;
    unsigned int nombre_bateau;

public :
    Terrain map;
    Jeu_humain(bool pour_jouer);
    ~Jeu_humain();
    bool perdu();
    bool tour_fini(const Attaque &atq);
    Attaque attaquer();
    bool mauvais_placement(const Bateau& B);
    void test_regression();
    void affiche_vector()const;

};



#endif