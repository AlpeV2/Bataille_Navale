#ifndef ATTAQUE_H
#define ATTAQUE_H
#include "terrain.h"

/*!
 * \file attaque.h
 * \author KARANFIL Alpay, TEKIN Emir, GUEDJALI ENES
*/

/*!
 * \class Attaque
 * \brief Une Attaque est constitué de 2 coordonnées permettant de savoir où se situe l'Attaque
*/

class Attaque {

    public:

        /*!
         *\brief Constructeur par défaut de la classe Attaque
        */
        Attaque();

        /*!
        * \brief Constructeur de la classe Attaque avec affectation des coordonnées pour x et y
        * \param coordx : entier positif pour choisir la position de l'Attaque en x
        * \param coordy : entier positif pour choisir la position de l'Attaque en y
        */
        Attaque(unsigned int coordx, unsigned int coordy);
        
        /*!
        * \brief Destructeur par défaut de la classe Attaque
        */
        ~Attaque();
        
        
        
        /*!
        * \brief Procédure qui permet de modifier les coordonnées d'une Attaque avec des valeurs données
        * \param x : entier positif qui permet de modifier la coordonnée en x
        * \param y : entier positif qui permet de modifier la coordonnée en y
        */
        void set_attaque(unsigned int x,unsigned int y);
        
        /*!
        * \brief accesseur pour la donnée x de l'Attaque
        * \return la coordonnée en x de l'Attaque
        */
        unsigned int get_coord_x()const;
        
        /*!
        * \brief accesseur pour la donnée y de l'Attaque
        * \return la coordonnée en y de l'Attaque
        */
        unsigned int get_coord_y()const;

        
            
        /*!
        * \brief Fonction qui permet de savoir si une Attaque est valide (ne peut-être tiré sur la même coordonnée) 
        * \param ter : Terrain sur lequel on regarde si l'Attaque est possible
        * \return un booléen permettant de savoir si l'Attaque est valide
        */
        bool attaquable(const Terrain& ter);
        
        /*!
         * \brief Procédure qui permet d'afficher les coordonnées d'une Attaque
        */
        void affiche_atq()const;

        /*!
        * \brief Test de regression permettant de savoir si l'ensemble des fonctions/procédures sont corrects
        */
        void test_regression();


    
    private :

        unsigned int coord[2];   /*!<Tableau de coordonnée pour l'Attaque*/
};

#endif
