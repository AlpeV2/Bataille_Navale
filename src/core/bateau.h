#ifndef _BATEAU_H
#define _BATEAU_H
#include <vector>
#include "attaque.h"

/*!
 * \file bateau.h
 * \author KARANFIL Alpay, TEKIN Emir, GUEDJALI ENES
*/


class Terrain;

/*!
 * \class Bateau
 * \brief Un Bateau est constitué d'une coordonnée etn x et y pour savoir où il se situe, d'une largeur, d'une longueur et d'un nombre de vie
*/
class Bateau {

    public: 

        /*!
        * \brief Constructeur par défaut de la classe Bateau
        */
        Bateau();
        
        /*!
        * \brief Constructeur de la classe Bateau, en remplaçant les coordonées par défaut par celles données en paramètre
        * \param x : permet de choisir la coordonée x du Bateau
        * \param y : permet de choisir la coordonnée y du Bateau
        */
        Bateau(unsigned int x,unsigned int y);
        
        /*!
        * \brief Destructeur de la classe Bateau
        */
        ~Bateau();
        
        
        
        /*!
        * \brief Mutateur permettant de changer les coordonnées du Bateau avec x et y données en paramètres 
        * \param x : entier positif qui permet de choisir la coordonnée x du Bateau
        * \param y : entier positif qui permet de choisir la coodonnée y du Bateau
        */
        void set_coord(unsigned int x,unsigned int y);
        
        /*!
        * \brief Mutateur permettant de changer les dimensions du Bateau avec la largeur et la longeur données en paramètres 
        * \param lar : entier positif qui permet de choisir la largeur du Bateau
        * \param lon : entier positif qui permet de choisir la longueur y du Bateau
        */
        void set_largeur_longueur(unsigned int lar, unsigned int lon);
        
        /*!
        * \brief Accesseur qui retourne l'état de vie du Bateau
        * \return un booléen permettant de savoir si le bateau est en vie
        */
        bool get_vie()const;
        /*!
        * \brief Accesseur qui retourne la largeur du Bateau
        * \return un entier positif qui coorespond à la largeur du Bateau
        */
        unsigned int get_largeur()const;

        /*!
        * \brief Accesseur qui retourne la longueur
        * \return un entier positif qui correspond à la longueur du Bateau
        */
        unsigned int get_longueur()const;

        /*!
        * \brief Accesseur qui retourne la position x du Bateau
        * \return un entier positif qui correpsond à la position x du Bateau
        */
        unsigned int get_pos_x()const;

        /*!
        * \brief Accesseur qui retourne la position y du Bateau
        * \return un entier positif qui correpsond à la position y du Bateau
        */
        unsigned int get_pos_y()const;
        
        
        
        /*!
        * \brief Fonction qui permet de savoir si le Bateau est en vie
        * \return un booléen qui permet de savoir si le Bateau est en vie
        */
        bool est_en_vie();

        /*!
        * \brief Fonction qui permet de savoir si le Bateau a été touché
        * \return un booléen qui permet de savoir si le Bateau est en vie
        */
        bool touche(const Attaque &a);

        /*!
        * \brief Test de regression permettant de savoir si l'ensemble des fonctions/procédures sont corrects
        */
        void test_regression();

    

    private: 
        bool en_vie;                    /*!<Booléen permettant de dire si le Bateau est en vie*/
        int nombre_vie_restant;         /*!<Entier permettant de connaitre le nombre de vie restante du Bateau*/
        unsigned int largeur;           /*!<Entier positif définissant la longueur du Bateau*/
        unsigned int longueur;          /*!<Entier positif définissant la largeur du Bateau*/
        unsigned int position[2];       /*!<Tableau d'entier positif permettant de définir les coordonnées du Bateau*/
        
        
        //std::vector<bool> sauvegarde_degat; //tableau stockant les dégats avec des Booléen (abandonnés)
        //std::vector< vector<bool> > sauvegarde_degat; //[taille_tableau_sauvegarde];
};

#endif 