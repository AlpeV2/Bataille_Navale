#ifndef JEU_SDL_H
#define JEU_SDL_H
#include "../core/jeu_humain.h"
#include "../core/jeu_ordi.h"
#include "../core/attaque.h"
#include "../core/bateau.h"
#include "../core/terrain.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <cstdlib>
#include <unistd.h>

using namespace std;

/*!
 * \file jeu_sdl.h
 * \author KARANFIL Alpay, TEKIN Emir, GUEDJALI ENES
*/

/*!
 * \class Jeu_sdl
 * \brief Classe qui permet de gérer l'affichage du jeu via SDL
*/

class Jeu_sdl{

    public :

        /*!
         * \brief Constructeur de la classe Jeu_sdl, avec la hauteur et la lageur donnée en paramètre
         * \param h : entier positif pour la hauteur
         * \param w : entier positif pour la lageur
        */
        Jeu_sdl(unsigned int h, unsigned int w);

        /*!
         * \brief Porcédure initialisation de la fenêtre 
         * \param h : entier positif pour la hauteur
         * \param w : entier positif pour la lageur
        */
        void init(unsigned int h, unsigned int w);
        
        /*!
         * \brief Procédure qui gère la boucle de jeu
        */
        void boucle_jeu();

        /*!
         * \brief Procédure qui gère les évènements du jeu
         * \param quit : Réference sur un booléen pour savoir si l'uitilisateur a quitté
        */
        void evenement_jeu(bool &quit);

        /*!
         * \brief Procédure pour afficher le jeu
        */
        void afficher_jeu();

        /*!
         * \brief Procédure qui affiche le Terrain de Jeu_humain ou de Jeu_ordi
         * \param map : Réference sur le Terrain a affiché
         * \param joueur : Booléen qui permet de savoir s'il s'agit de Jeu_humain ou de Jeu_ordi
        */
        void afficher_map(const Terrain &map,bool joueur);

        /*!
         * \brief Procédure qui permet de gérer l'action du MENU
         * \param quit : Réference sur un booléen pour savoir si l'utilisateur a quitté
        */
        void action_menu(bool &quit);

        /*!
         * \brief Procédure qui permet d'afficher l'ecran MENU
        */
        void afficher_menu();
        
        /*!
         * \brief Procédure qui permet de gérer l'action du choix des preset
         * \param quit : Réference sur un booléen pour savoir si l'utilisateur a quitté
        */
        void action_choix_preset(bool &quit);
        
        /*!
         * \brief Procédure qui permet d'afficher l'ecran CHOIX_PRESET
        */
        void afficher_choix_preset();

        /*!
         * \brief Procédure qui permet de placer les Bateau
         * \param quit : Réference sur un booléen pour savoir si l'utilisateur a quitté
        */
        void action_placement_bateau(bool &quit);
        
        /*!
         * \brief Procédure qui permet d'afficher l'ecran PLACEMENT_BATEAU
        */
        void afficher_placement_bat();

        /*!
        * \brief Procédure qui permet d'interagir avec l'ecran ATTAQUE
        * \param quit : Réference sur un booléen pour savoir si l'utilisateur a quitté
        */
        void action_tour_attaque(bool &quit);
        
        /*!
         * \brief Procédure qui permet d'afficher l'ecran d'ATTAQUE
        */
        void afficher_tour_attaque();

        /*!
         * \brief Procédure qui permet d'intéragir avec l'ecran DEFENSE
         * \param quit : Réference sur un booléen pour savoir si l'utilisateur a quitté
        */
        void action_tour_defendre(bool &quit);
        
        /*!
         * \brief Procédure qui permet d'afficher l'ecran DEFENSE
        */
        void afficher_tour_defendre();

        /*!
         * \brief Procédure qui permet d'intéragir avec l'ecran FIN_JEU
         * \param quit : Réference sur un booléen pour savoir si l'utilisateur a quitté
        */
        void action_fin_jeu(bool &quit);
        
        /*!
         * \brief Procédure qui permet d'afficher l'ecran FIN_JEU
        */
        void afficher_fin_jeu();

        /*!
        * \brief Les différents écrans possibles lors du jeu
        */
        enum ecran {
            MENU=0,             /*!<L'écran du MENU*/
            CHOIX_PRESET=1,     /*!<L'écran du CHOIX_PRESET*/
            PLACEMENT_BATEAU=2, /*!<L'écran du PLACEMENT_BATEAU*/
            ATTAQUE=3,          /*!<L'écran lors de l'ATTAQUE*/
            DEFENSE=4,          /*!<L'écran lorsque l'ordinateur tir*/
            FIN_JEU=5           /*!<L'écran de FIN_JEU*/
        };

    private :


        Jeu_humain JH;  /*<Jeu_humain*/
        Jeu_ordi JO;    /*!<Jeu_ordi*/

        ecran e;        /*!<ecran*/
        int preset;     /*!<preset pour savoir le nombre de Bateau a avoir et leurs dimensions*/

        int width;      /*!<Taille de la fenêtre en largeur*/
        int height;     /*!<Taille de la fenêtre en hauteur*/

        unsigned int indice_bateau; /*!<Entier positif permettant de connaître le Bateau*/
        bool tour_ordi;             /*!<Booléen permettant de savoir s'il s'agit du tour de Jeu_ordi*/
        bool clique;                /*!<Booléen permettant de savoir si l'utilisateur a cliqué*/
        bool victoire;              /*!<Booléen permettant de savoir si le jeu doit prendre fin*/
        bool son_win;               /*!<Booléen permettant de savoir si le son doit se jouer en cas de victoire*/

        int taille_map;             /*!<Entier positif de la carte*/
        int taille_x;               /*!<Entier permettant de regler la taille du rectangle en x*/
        int taille_y;               /*!<Entier permettant de rehler la taille du rectangle en y*/
        int pos_x;                  /*!<Entier permettant de postionner le rectangle en x*/
        int pos_y;                  /*!<Entier permettant de positionner le rectangle en y*/

        int taille_x_panneau;       /*!<Entier permettant de regler la taille du rectangle en x*/
        int taille_y_panneau;       /*!<Entier permettant de regler la taille du rectangle en x*/
        int pos_x_panneau;          /*!<Entier permettant de postionner le rectangle en x*/
        int pos_y_panneau;          /*!<Entier permettant de positionner le rectangle en y*/
        

        SDL_Surface* fond_menu;         /*!<La surface du fond dans le menu*/
        SDL_Surface* fond_jouer;        /*!<La surface du fond pour jouer*/
        SDL_Surface* fond_quitter;      /*!<La surface du fond pour quitter*/
        SDL_Surface* placement_bat;     /*!<La surface du placement des Bateau*/
        SDL_Surface* placement_menu;    /*!<La surface du placement pour le menu*/
        SDL_Surface* preset1_im;        /*!<La surface du preset 1 de l'image*/
        SDL_Surface* preset2_im;        /*!<La surface du preset 2 de l'image*/
        SDL_Surface* preset3_im;        /*!<La surface du preset 3 de l'image*/
        SDL_Surface* votre_ter_surface; /*!<La surface du Terrain de Jeu_humain*/
        SDL_Surface* ter_adverse_surface;   /*!<La surface du Terrain de Jeu_ordi*/
        SDL_Surface* bateau1_surf;          /*!<La surface du Bateau*/
        SDL_Surface* bateau_detruit_surf;   /*!<La surface d'un Bateau détruit*/
        SDL_Surface* bateau1_toucher_surf;  /*!<La Surface d'un bateau détruit*/
        SDL_Surface* placez_bateau_surf;    /*!<La surface pour placer les Bateau*/
        SDL_Surface* eau_surf;              /*!<La surface de l'eau*/
        SDL_Surface* croix_surf;            /*!<La surface de la croix (tir)*/
        SDL_Surface* continuer_surf;        /*!<La surface du message continuer*/
        SDL_Surface* attaquer_surf;         /*!<La surface de l'attaque*/
        SDL_Surface* tour_adverse_surf;     /*!<La surface du message tour adverse*/
        SDL_Surface* victoire_surf;         /*!<La surface du message victoire*/
        SDL_Surface* defaite_surf;          /*!<La surface du message defaite*/
        SDL_Surface* vous_avez_toucher_surf;/*!<La surface du message toucher*/
        SDL_Surface* vous_avez_detruit_surf;/*!<La surface du message detruit*/







        SDL_Texture* Menu_Text;             /*!<La texture pour le menu*/
        SDL_Texture* Jouer_Text;            /*!<La texture du fond pour jouer*/
        SDL_Texture* Quitter_Text;          /*!<La texture du fond pour quitter*/
        SDL_Texture* placement_Text;        /*!<La texture du placement des Bateau*/
        SDL_Texture* placement_menu_text;   /*!<La texture du placement pour le menu*/
        SDL_Texture* preset1_im_text;       /*!<La texture du preset 1 de l'image*/
        SDL_Texture* preset2_im_text;       /*!<La texture du preset 2 de l'image*/
        SDL_Texture* preset3_im_text;       /*!<La texture du preset 3 de l'image*/
        SDL_Texture* Votre_ter_texte;       /*!<La texture du Terrain de Jeu_humain*/
        SDL_Texture* Terrain_adv_texte;     /*!<La texture du Terrain de Jeu_ordi*/
        SDL_Texture* bateau1_text;          /*!<La texture du Bateau*/
        SDL_Texture* bateau1_toucher_text;  /*!<La texture du Bateau touche*/
        SDL_Texture* bateau_detruit_text;   /*!<La texture d'un Bateau détruit*/
        SDL_Texture* placez_bateau_text;    /*!<La texture pour placer les Bateau*/
        SDL_Texture* eau_text;              /*!<La texture de l'eau*/
        SDL_Texture* croix_text;            /*!<La texture de la croix (tir)*/
        SDL_Texture* continuer_text;        /*!<La texture du message continuer*/
        SDL_Texture* attaquer_text;         /*!<La texture de l'attaque*/
        SDL_Texture* tour_adverse_text;     /*!<La texture du message tour adverse*/
        SDL_Texture* victoire_text;         /*!<La texture du message victoire*/
        SDL_Texture* defaite_text;          /*!<La texture du message defaite*/
        SDL_Texture* vous_avez_toucher_text;/*!<La texture du message toucher*/
        SDL_Texture* vous_avez_detruit_text;/*!<La texture du message detruit*/

        

        SDL_Window * window;                /*!<Fenêtre*/
        SDL_Renderer * renderer;            /*!<Rendu*/
        SDL_Event event;                    /*!<Evenement SDL*/
        Mix_Music *music_fond;              /*!<Son de fond*/
        Mix_Music *son_gagner;              /*!<Son de victoire*/
        Mix_Music *son_perdu;               /*!<Son de défaite*/
        Mix_Chunk *touche_son;              /*!<Son de tir réussi*/
        Mix_Chunk *rate_son;                /*!<Son de tir raté*/
        Mix_Chunk *detruit_son;             /*!<Son de Bateau détruit*/

};

#endif








