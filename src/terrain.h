#ifndef _TERRAIN_H
#define _TERRAIN_H


class Bateau;
class Attaque;


class Terrain {

public: 
    enum CaseEtat { VIDE=0, OCCUPE=1, TIRER=2 };

    Terrain();
    ~Terrain();

    unsigned int get_taille_terrain()const{return taille_terrain;}
    void test_regression();
    bool attaquable_terrain(int x, int y) const { return Tableau2D[x][y]!=TIRER; }
    CaseEtat get_case(int x, int y)const {return Tableau2D[x][y];}
    void modif_case_bateau (const Bateau &bat);
    void modif_case_attaque (const Attaque &att);
    void affichage_terrain();

private:
    CaseEtat **Tableau2D;
    unsigned int taille_terrain;
    

};

#endif 