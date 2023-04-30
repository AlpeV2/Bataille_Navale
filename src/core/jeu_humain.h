#ifndef JEU_HUMAIN_H
#define JEU_HUMAIN_H

#include "ordinateur.h"
#include "terrain.h"
#include "bateau.h"

using namespace std;

class Attaque;
class Jeu_ordi;

/*!
 * \file attaque.h
 * \author KARANFIL Alpay, TEKIN Emir, GUEDJALI ENES
*/

/*!
 * \class Jeu_humain
 * \brief Jeu_humain permet de gérer toutes les actions possibles pour l'humain (positionnement de bateaux,tir,état de santé)
 *
*/
class Jeu_humain{

    private :
                
        unsigned int nombre_bateau;     /*!<Le nombre de Bateau*/
        Terrain map;                    /*!<Le Terrain de l'humain*/
        Attaque attaque_membre;         /*!<L'Attaque de l'humain*/
        vector<Bateau> ship;            /*!<Le vector de Bateau*/



    public :
        /*!
         * \brief Constructeur par défaut de la classe Jeu_humain
        */
        Jeu_humain();

        /*!
         * \brief Destructeur de la classe Jeu_humain
        */
        ~Jeu_humain();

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
         * \brief Mutateur permettant de modifier le Bateau
         * \param B : Le Bateau a affecté 
        */
        void set_bateau(Bateau B);

        /*!
         * \brief Mutateur permettant de modifier le nombre de Bateau
         * \param n : entier positif qui remplaçera le nombre de Bateau 
        */
        void set_nbr_bateau(unsigned int n);

        /*!
         * \brief Procédure qui met à jour le Bateau sur le Terrain
        */
        void update_map();

        /*!
         * \brief Fonction qui permet de savoir si le Jeu_humain a perdu
         * \return Un booléen qui permet de savoir si l'humain a perdu
        */
        bool perdu();

        /*!
         * \brief Fonction qui permet de savoir si un Bateau est détruit
         * \return Un booléen qui permet de savoir si un Bateau est détruit
        */
        bool bateau_detruit();

        /*!
         * \brief Procédure qui enlève un Bateau du vector
         * \param i : L'indice du Bateau à enlever
        */
        void enleve_bateau_vector(int i);

        /*!
         * \brief Procédure qui permet d'affecter une Attaque à l'Attaque membre de la classe
         * \param A : L'Attaque à affecter
        */
        void attaquer(const Attaque &A);

        /*!
         * \brief Fonction qui permet de savoir si le Bateau est mal positionné sur le Terrain
         * \param B : Un Bateau à positionner
         * \return Un booléen qui permet de savoir si le Bateau est mal positionné 
        */
        bool mauvais_placement(const Bateau& B);

        /*!
         * \brief Fonction qui permet de savoir si l'Attaque donné est attaquable
         * \param A : L'Attaque à vérifier
         * \param JO : Le Terrain qu'il faut vérifier (Le Jeu_ordi)
         * \return Un booléen qui permet de savoir si l'Attaque est bien positionné
        */
        bool mauvaise_attaque(Attaque A, const Jeu_ordi &JO);

        /*!
         * \brief Procédure qui permet d'afficher le vector de Bateau et leurs coordonnées
        */
        void affiche_vector()const;

        /*!
         * \brief Procédure pour la boucle de jeu du côté Humain
         * \param JO : Le Jeu_ordi sur lequel l'humain agit
        */
        void action_humain(Jeu_ordi& JO);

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
         * \brief Procédure qui permet de gérer leurs tailles en fonction du preset placé, lorsque l'utilisateur veut placé automatiquement ses Bateau
         * \param preset : Permet de choisir le preset voulu du jeu
        */
        void set_bateau_preset_auto(const unsigned int preset);


        /*!
         * \brief Procédure qui permet de gérer leurs tailles en fonction du preset placé, lorsque l'utilisateur veut placé manuellement ses Bateau
         * \param preset : Le preset passé en paramètre, permet de choisir les tailles des Bateau
         * \param indice : L'indice du Bateau passé
         * \param B : Le Bateau passé en paramètre
        */
        void set_bateau_preset_manuelle(const unsigned int preset,unsigned int indice,Bateau &B);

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