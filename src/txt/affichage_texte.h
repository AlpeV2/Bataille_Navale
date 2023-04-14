#ifndef AFFICHAGE_TEXTE_H
#define AFFICHAGE_TEXTE_H
#include "../core/terrain.h"


/*!
 * \file attaque.h
 * \author KARANFIL Alpay, TEKIN Emir, GUEDJALI ENES
*/

/*!
 * \class Affichage_texte
 * \brief Classe qui permet de faire l'affichage du jeu en mode texte
*/

class Affichage_texte{

    public :
        /*!
         * \brief Constructeur pour la classe Affichage_texte
         * \param map : Le Terrain a affiché
         * \param joueur : S'il s'agit du joueur ou de l'ordinateur
        */
        Affichage_texte(const Terrain& map, bool joueur);
        
    private:
        /*!
         * \brief Procédure qui permet l'affichage en mode texte
         * \param map : Le Terrain a affiché
         * \param joueur : S'il s'agit du joueur ou de l'ordinateur
        */
        void afficher_map(const Terrain& map, bool joueur);
};
#endif