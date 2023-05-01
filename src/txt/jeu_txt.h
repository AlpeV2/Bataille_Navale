#ifndef JEU_TXT_H
#define JEU_TXT_H
#include "../core/jeu_humain.h"
#include "../core/jeu_ordi.h"
#include "../core/attaque.h"
#include "../core/bateau.h"
#include "../core/terrain.h"
#include "affichage_texte.h"
#include <iostream>

/*!
 * \file attaque.h
 * \author KARANFIL Alpay, TEKIN Emir, GUEDJALI ENES
*/

/*!
 * \class Jeu_txt 
 * \brief Permet de lancer le jeu en texte et de gérer l'affichage texte
*/
class Jeu_txt {

    private : 

        Jeu_humain JH;      /*!<Jeu_humain qui correspond au joueur Humain*/
        Jeu_ordi JO;        /*!<jeu_ordi qui correspond à l'ordinateur*/

    public :

        
        
        /*!
         * \brief Constructeur par défaut de la classe Jeu_txt
        */
        Jeu_txt();

        /*!
         * \brief Procédure qui permet de régler les paramètres pour le jeu (nombre de Bateau et leurs positionnements)
        */
        void settings();

        /*!
         * \brief procédure qui permet de lancer la boucle de jeu
        */
        void run();
};

#endif
