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
    Terrain map;
public :
    
    
    Jeu_ordi();
    ~Jeu_ordi();

    const Terrain& get_terrain()const;
    const Bateau& get_bateau(int i)const;
    Bateau& get_bateau(int i);
    unsigned int get_nombre_bateau()const;

    void set_nbr_bateau(unsigned int n);
    
    void set_bateau();
    bool bateau_detruit();
    void enleve_bateau_vector(int i );
    bool perdu();
    void rand_x_y();
    Attaque attaquer();
    bool mauvais_placement(const Bateau& B);
    void affiche_vector()const;
    void action_ordi(Jeu_humain& JH);
    void test_regression();

    void modif_case_detruit(const Bateau& B);
    void modif_case_touche(const Attaque& atq);
    void modif_case_attaque(const Attaque& atq);
};



#endif