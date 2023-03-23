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
    unsigned int nombre_bateau;

public :
    std::vector<Bateau> ship;
    Terrain map;
    Jeu_humain();
    ~Jeu_humain();
    unsigned int get_nombre_bateau()const;
    bool perdu();
    bool bateau_detruit();
    void bateau_modif_detruit();
    Attaque attaquer();
    bool mauvais_placement(const Bateau& B);
    void test_regression();
    void affiche_vector()const;

};



#endif