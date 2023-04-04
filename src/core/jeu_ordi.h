#ifndef JEU_ORDI_H
#define JEU_ORDI_H

#include "ordinateur.h"
#include "terrain.h"
#include "bateau.h"
#include "jeu_humain.h"

class Attaque;


class Jeu_ordi{

private :
    Ordinateur ordi;
    
    unsigned int x;
    unsigned int y;
    unsigned int nombre_bateau;
    std::vector<Bateau> ship;

public :
    
    Terrain map;
    Jeu_ordi();
    ~Jeu_ordi();
    const Bateau& GetBateau(int i )const{return ship[i];}
    Bateau& GetBateau(int i ) {return ship[i];}
    unsigned int get_nombre_bateau()const;
    bool bateau_detruit();
    void enleve_bateau_vector(int i );
    bool perdu();
    void rand_x_y();
    Attaque attaquer();
    bool mauvais_placement(const Bateau& B);
    void affiche_vector()const;
    void action_ordi(Jeu_humain& JH);
    void test_regression();
};



#endif