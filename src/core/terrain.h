#ifndef _TERRAIN_H
#define _TERRAIN_H

/*!
 * \file bateau.h
 * \author KARANFIL Alpay, TEKIN Emir, GUEDJALI ENES
*/


class Bateau;
class Attaque;


/*!
 * \class Terrain
 * \brief Un Terrain est défini par différents états
*/
class Terrain {

    public:

        /*!
        * \brief Les différents états possible sur le Terrain
        */
        enum CaseEtat { 
            VIDE=0,         /*!<La case est vide*/
            OCCUPE=1,       /*!<La case est occupé par un Bateau*/
            TIRER=2 ,       /*!<Il y a eu un tir mais il n'a pas touché de Bateau*/
            TOUCHE=3,       /*!<Il y a eu un tir qui a touché un Bateau*/
            DETRUIT = 4     /*!<Le Bateau est détruit*/
            };


        /*!
        * \brief Constructeur par défaut de la classe Terrain
        */
        Terrain();

        /*!
        * \brief Destructeur par défaut de la classe Terrain
        */
        ~Terrain();

        /*!
        * \brief Accesseur qui retourne la taille du Terrain
        * \return un entier positif qui correspond à la taille du Terrain
        */
        unsigned int get_taille_terrain()const;

        /*!
        * \brief Accesseur qui retourne l'état d'une case dans le Terrain
        * \param x : entier qui correspond à la coordonnée x
        * \param y : entier qui correspond à la coordonnée y
        * \return l'état de la Case 
        */
        CaseEtat get_case(int x, int y)const{return Tableau2D[x][y];}



        /*!
        * \brief Fonction qui permet de savoir si une coordonnée du Terrain est attaquable
        * \param x : entier qui permet de définir la coordonnée x du Terrain 
        * \param y : entier qui permet de définir la coordonnée y du Terrain
        * \return un booléen qui permet de savoir 
        */
        bool attaquable_terrain(int x, int y) const;
        
        /*!
        * \brief Procédure qui permet de modifier l'état de la Case par OCCUPE
        * \param bat : Prend un Bateau, se base sur les coordonnées du Bateau donnée en paramètre
        */
        void modif_case_bateau (const Bateau &bat);

        /*!
        * \brief Procédure qui permet de modifier l'état de la Case par TIRER
        * \param att : Prend une Attaque, se base sur les coordonnées de l'Attaque donnée en paramètre
        */
        void modif_case_tirer (const Attaque &att);

        /*!
        * \brief Procédure qui permet de modifier l'état de la Case par TOUCHE
        * \param atq : Prend une Attaque, se base sur les coordonnées de l'Attaque donnée en paramètre
        */
        void modif_case_touche (const Attaque &atq);

        /*!
        * \brief Procédure qui permet de modifier l'état de la Case par DETRUIT
        * \param bat : Prend un Bateau, se base sur les coordonnées du Bateau donnée en paramètre
        */
        void modif_case_detruit (const Bateau &bat);

        /*!
        * \brief Test de regression permettant de savoir si l'ensemble des fonctions/procédures sont corrects
        */
        void test_regression();
        
    private:
        
        CaseEtat **Tableau2D;           /*!<Tableau de Case d'état*/
        unsigned int taille_terrain;    /*!<taille du Terrain*/
    

};

#endif 