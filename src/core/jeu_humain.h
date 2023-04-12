#ifndef JEU_HUMAIN_H
#define JEU_HUMAIN_H

#include "ordinateur.h"
#include "terrain.h"
#include "bateau.h"

class Attaque;
class Jeu_ordi;

class Jeu_humain{

private :
    
    unsigned int x;
    unsigned int y;
    unsigned int nombre_bateau;
    std::vector<Bateau> ship;
    Terrain map;

public :
    
    Jeu_humain();
    ~Jeu_humain();

    const Terrain& get_terrain()const;
    const Bateau& get_bateau(int i)const;
    Bateau& get_bateau(int i);
    unsigned int get_nombre_bateau()const;

    bool perdu();
    bool bateau_detruit();
    void enleve_bateau_vector(int i);
    Attaque attaquer();
    bool mauvais_placement(const Bateau& B);
    void test_regression();
    void affiche_vector()const;
    void action_humain(Jeu_ordi& JO);
    void rand_x_y();


    void modif_case_detruit(const Bateau& B);
    void modif_case_touche(const Attaque& atq);
    void modif_case_attaque(const Attaque& atq);


};



#endif