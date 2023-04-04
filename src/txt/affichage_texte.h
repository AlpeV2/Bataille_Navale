#ifndef AFFICHAGE_TEXTE_H
#define AFFICHAGE_TEXTE_H
#include "../core/terrain.h"

class Affichage_texte{

public :
    Affichage_texte(const Terrain& map, bool joueur);
    
private:
    void afficher_map(const Terrain& map, bool joueur);
  
};



#endif