#ifndef _TERRAIN_H
#define _TERRAIN_H



class Terrain {

public: 
    enum CaseEtat { VIDE=0, OCCUPE=1, TIRER=2 };
    Terrain();
    bool attaquable(int x, int y) { return Tableau2D[x][y]!=TIRER; }


private:
    CaseEtat Tableau2D[16][16];

    //void modif_case(const bateau &b , const attaque &a, Tableau2D); 

};

#endif 