#ifndef _ORDINATEUR_H
#define _ORDINATEUR_H

#include<vector>
#include "attaque.h"
using namespace std;

/*!
 * \class Coord
 * \brief Classe Coord qui permet de donner une précision pour l'ordinateur
*/
class Coord 
{ 
    public:

        unsigned int x; /*!<Position pour la coordonnée x*/
        unsigned int y; /*!<Position pour la coordonnée y*/
        
        /*!
         * \brief Fonction qui permet de comparer 2 coordonnées
         * \param cod : La coordonnée à comparer
         * \return Un booléen qui permet de dire si les 2 Coord sont égaux
        */
        bool operator==(const Coord &cod){ return (x== cod.x) && (y== cod.y); }  

        /*!
         * \brief Constructeur de la Classe Coord par affectation
         * \param z : entier positif qui remplaçera x
         * \param w : entier positif qui remplaçera y 
        */
        Coord(unsigned int z,unsigned int w){x=z;y=w;}
};


/*!
 * \class Ordinateur
 * \brief Classe qui permet de définir l'ordinateur 
*/
class Ordinateur {

    public:

        unsigned int aleatoire_x;       /*!<Coordonnée x*/
        unsigned int aleatoire_y;       /*!<Coordonnée y*/
        vector<Coord>cible_potentiel;   /*!<Vector de Bateau*/

        /*!
         * \brief Constructeur par défaut de l'Ordinateur
        */
        Ordinateur(){aleatoire_x =0, aleatoire_y = 0;};


        
        /*!
         * \brief Procédure qui permet de génerer aléatoirement x et y
        */
        void tir_simple();

        /*!
         * \brief Procédure qui permet de donner la prochaine cible à attaquer pour l'ordinateur
         * \param ter : Le Terrain du joueur
         * 
        */
        void liste_coord (const Terrain &ter); 

        /*!
         * \brief Procédure qui permet d'ajouter les prochaines cibles potentiels
         * \param local : Coord qui permet de situer les prochaines Attaque
         * \param ter : Le Terrain sur lequel on obsèrve les prochaines Attaque
        */
        void mise_a_jour_cible_potentiel(const Coord &local,const Terrain &ter);
        
        /*!
         * \brief Procédure qui permet d'enlver les cibles potentiels une fois le Bateau détruit
         * \param cod : Coord qui permet de situer les prochaines Attaque
         * \param ter : Le Terrain 
        */
        void enleve_bateau_detruit(const Coord &cod,const Terrain &ter);

        /*!
         * \brief Procédure qui permet d'afficher les cibles potentiels
        */
        void affiche_liste();

        /*!
         * \brief Fonction qui permet de savoir si l'Attaque est correct
         * \param x : entier positif qui permet de donnée la coordonnée x 
         * \param y : entier positif qui permet de donnée la coordonnée y
        */
        bool mauvaise_attaque(unsigned int x, unsigned int y );

        /*!
         * \brief Procédure qui permet d'afficher les valeurs x et y de l'Ordinateur
        */
        void afficher_tir_val();

        /*!
        * \brief Test de regression permettant de savoir si l'ensemble des fonctions/procédures sont corrects
        */
        void test_regression();
    
};

#endif 
