#ifndef JEU_ORDI_H
#define JEU_ORDI_H

#include "ordinateur.h"
#include "terrain.h"
#include "bateau.h"
#include "jeu_humain.h"

/*!
 * \file attaque.h
 * \author KARANFIL Alpay, TEKIN Emir, GUEDJALI ENES
*/


class Attaque;

/*!
 * \class Jeu_ordi
 * \brief Permet de gérer l'ordinateur (postionnement des Bateaux et tir)
*/
class Jeu_ordi{

    private :
        
        Ordinateur ordi;        /*!<La classe Ordinateur*/     
        unsigned int x;         /*!<Coord x pour placer Attaque et Bateau*/
        unsigned int y;         /*!<Coord y pour placer Attaque et Bateau*/
        unsigned int nombre_bateau; /*!<Le nombre de Bateau*/
        std::vector<Bateau> ship;   /*!<Le vector de Bateau*/
        Terrain map;                /*!<Le Terrain de l'Ordinateur*/

    public :
    
        /*!
         * \brief Constructeur par défaut de la classe Jeu_ordi
        */
        Jeu_ordi();

        /*!
         * \brief Destructeur de la classe Jeu_ordi
        */
        ~Jeu_ordi();

        /*!
         * \brief Accesseur permettant de renvoyer le Terrain
         * \return Le Terrain de l'humain 
        */
        const Terrain& get_terrain()const;

        /*!
         * \brief Accesseur permettant de renvoyer le Bateau à l'indice i (sans pouvoir modifier ses données)
         * \param i : L'indice du Bateau à renvoyer
         * \return Le Bateau à l'indice i 
        */
        const Bateau& get_bateau(int i)const;

        /*!
         * \brief Accesseur permettant de renvoyer le Bateau à l'indice i (sans const, donc possible de modifier ses données)
         * \param i : L'indice du Bateau à renvoyer
         * \return Le Bateau à l'indice i 
        */
        Bateau& get_bateau(int i);

        /*!
         * \brief Accesseur permettant de renvoyer le nombre de Bateau de Jeu_humain
         * \return Le nombre de Bateau
        */
        unsigned int get_nombre_bateau()const;

        /*!
         * \brief Mutateur permettant de modifier le nombre de Bateau
         * \param n : entier positif qui remplaçera le nombre de Bateau 
        */
        void set_nbr_bateau(unsigned int n);

        /*!
         * \brief Mutateur permettant de modifier le Bateau
         * \param x : La largeur 
         * \param y : La longueur 
        */
        void set_bateau(unsigned int x,unsigned int y);

        /*!
         * \brief Fonction qui permet de savoir si un Bateau est détruit
         * \return Un booléen qui permet de savoir si un Bateau est détruit
        */
        bool bateau_detruit();

        /*!
         * \brief Procédure qui enlève un Bateau du vector
         * \param i : L'indice du Bateau à enlever
        */
        void enleve_bateau_vector(int i );

        /*!
         * \brief Fonction qui permet de savoir si le Jeu_humain a perdu
         * \return Un booléen qui permet de savoir si l'humain a perdu
        */
        bool perdu();

        /*!
         * \brief Procédure pour tirer aléatoirement x et y 
        */
        void rand_x_y();

        /*!
         * \brief Procédure pour renvoyer une Attaque aléatoire 
        */
        Attaque attaquer();

        /*!
         * \brief Fonction qui permet de savoir si le Bateau est mal positionné sur le Terrain
         * \param B : Un Bateau à positionner
         * \return Un booléen qui permet de savoir si le Bateau est mal positionné 
        */
        bool mauvais_placement(const Bateau& B);

        /*!
         * \brief Procédure qui permet d'afficher le vector de Bateau et leurs coordonnées
        */
        void affiche_vector()const;

        /*!
         * \brief Procédure pour la boucle de jeu du côté Humain
         * \param JH : Le Jeu_humain sur lequel l'ordi agit
        */
        void action_ordi(Jeu_humain& JH);
        
        /*!
         * \brief Fonction qui modifie le Terrain en le mettant DETRUIT
         * \param B : Le Bateau qui est détruit
        */
        void modif_case_detruit(const Bateau& B);

        /*!
         * \brief Fonction qui modifie le Terrain en le mettant TOUCHE
         * \param atq : L'Attaque 
        */
        void modif_case_touche(const Attaque& atq);

        /*!
         * \brief Fonction qui modifie le Terrain en le mettant TIRER
         * \param atq : L'Attaque 
        */
        void modif_case_attaque(const Attaque& atq);

        /*!
         * \brief Procédure qui permet de positionner et de gérer le nombre de Bateau et leurs tailles en fonction du preset placé
         * \param preset : Permet de choisir le preset voulu du jeu
        */
        void set_bateau_preset(const unsigned int preset);

        /*!
         * \brief Procédure qui peremt de connaître le nombre de Bateau via le preset
         * \param preset : Le preset passé en paramètre
        */
        void set_nbr_bateau_via_preset(const unsigned int preset);

        
        /*!
        * \brief Test de regression permettant de savoir si l'ensemble des fonctions/procédures sont corrects
        */    
        void test_regression();
    

};



#endif