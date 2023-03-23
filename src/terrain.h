#ifndef _TERRAIN_H
#define _TERRAIN_H


class Bateau;
class Attaque;


class Terrain {

public: 
    enum CaseEtat { VIDE=0, OCCUPE=1, TIRER=2 , TOUCHE=3, DETRUIT = 4};

    Terrain();
    ~Terrain();

    bool attaquable_terrain(int x, int y) const { return Tableau2D[x][y]!=TIRER; } 
    void modif_case_bateau (const Bateau &bat);
    void modif_case_attaque (const Attaque &att);
    void modif_case_touche (const Attaque &atq);
    void modif_case_detruit ( Bateau &bat);
    void affichage_terrain_ordi();
    void affichage_terrain();

    //ACCESSEUR
    unsigned int get_taille_terrain()const{return taille_terrain;}
    CaseEtat get_case(int x, int y)const {return Tableau2D[x][y];}
    
    void test_regression();
private:
    CaseEtat **Tableau2D;
    unsigned int taille_terrain;
    

};

#endif 