#ifndef JEU_HUMAIN_H
#define JEU_HUMAIN_H

#include "ordinateur.h"
#include "terrain.h"
#include "bateau.h"

using namespace std;

class Attaque;
class Jeu_ordi;

class Jeu_humain{

private :
    
    unsigned int nombre_bateau;
    Terrain map;
    Attaque attaque_membre;
    unsigned int nbr_bat;

    vector<Bateau> ship;

public :
    
    Jeu_humain();
    ~Jeu_humain();

    const Terrain& get_terrain()const;
    const Bateau& get_bateau(int i)const;
    Bateau& get_bateau(int i);
    unsigned int get_nombre_bateau()const;

    void set_bateau(Bateau B);
    void set_nbr_bateau(unsigned int n);

    void update_map();
    bool perdu();
    bool bateau_detruit();
    void enleve_bateau_vector(int i);
    void attaquer(const Attaque &A);
    bool mauvais_placement(const Bateau& B);
    bool mauvaise_attaque(Attaque A, const Jeu_ordi &JO);
    void test_regression();
    void affiche_vector()const;
    void action_humain(Jeu_ordi& JO);

    void modif_case_detruit(const Bateau& B);
    void modif_case_touche(const Attaque& atq);
    void modif_case_attaque(const Attaque& atq);


};



#endif