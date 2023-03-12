#ifndef _TERRAIN_H
#define _TERRAIN_H

#include "bateau.h"

class Attaque;


class Terrain {

public: 
    enum CaseEtat { VIDE=0, OCCUPE=1, TIRER=2 };

    Terrain();
    ~Terrain();

    bool attaquable(int x, int y) const { return Tableau2D[x][y]!=TIRER; }


private:
    CaseEtat **Tableau2D = new CaseEtat* [16];
    unsigned int taille_terrain = 16;
    void modif_case_bateau (const Bateau &bat);
    void modif_case_attaque (const Attaque &att);

};

#endif 