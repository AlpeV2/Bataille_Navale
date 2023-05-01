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

class Jeu_sdl{

public :

    Jeu_sdl(unsigned int h, unsigned int w);
    void init(unsigned int h, unsigned int w);
    void boucle_jeu();
    void evenement_jeu(bool &quit);
    void afficher_jeu();

    void afficher_map(const Terrain &map,bool joueur);

    void action_menu(bool &quit);
    void afficher_menu();
    
    void action_choix_preset(bool &quit);
    void afficher_choix_preset();

    void action_placement_bateau(bool &quit);
    void afficher_placement_bat();

    void action_tour_attaque(bool &quit);
    void afficher_tour_attaque();

    void action_tour_defendre(bool &quit);
    void afficher_tour_defendre();

    void action_fin_jeu(bool &quit);
    void afficher_fin_jeu();

    enum ecran {
        MENU=0,
        CHOIX_PRESET=1,
        PLACEMENT_BATEAU=2,
        ATTAQUE=3,
        DEFENSE=4,
        FIN_JEU=5
    };

private :


    Jeu_humain JH;
    Jeu_ordi JO;

    ecran e;
    int preset;

    int width;
    int height;

    unsigned int indice_bateau;
    bool tour_ordi;
    bool clique;
    bool victoire;
    bool son_win;

    int taille_map;
    int taille_x;
    int taille_y; 
    int pos_x;
    int pos_y;

    int taille_x_panneau = 0.40*min(width,height);
    int taille_y_panneau = (1.0/4.0)*taille_x; 
    int pos_x_panneau = (int)((8.5/10.0)*width - (taille_x/2));
    int pos_y_panneau = (int)((0.05*height - (taille_y/2)));
    

    SDL_Surface* fond_menu;
    SDL_Surface* fond_jouer;
    SDL_Surface* fond_quitter;
    SDL_Surface* placement_bat;
    SDL_Surface* placement_menu;
    SDL_Surface* preset1_im;
    SDL_Surface* preset2_im;
    SDL_Surface* preset3_im;
    SDL_Surface* votre_ter_surface;
    SDL_Surface* ter_adverse_surface;   
    SDL_Surface* bateau1_surf; 
    SDL_Surface* bateau_detruit_surf; 
    SDL_Surface* bateau1_toucher_surf;  
    SDL_Surface* placez_bateau_surf;  
    SDL_Surface* eau_surf;  
    SDL_Surface* croix_surf;
    SDL_Surface* continuer_surf;
    SDL_Surface* attaquer_surf;
    SDL_Surface* tour_adverse_surf;
    SDL_Surface* victoire_surf;
    SDL_Surface* defaite_surf;
    SDL_Surface* vous_avez_toucher_surf;
    SDL_Surface* vous_avez_detruit_surf;







    SDL_Texture* Menu_Text;
    SDL_Texture* Jouer_Text;
    SDL_Texture* Quitter_Text;
    SDL_Texture* placement_Text;
    SDL_Texture* placement_menu_text;
    SDL_Texture* preset1_im_text;
    SDL_Texture* preset2_im_text;
    SDL_Texture* preset3_im_text;
    SDL_Texture* Votre_ter_texte;
    SDL_Texture* Terrain_adv_texte;
    SDL_Texture* bateau1_text; 
    SDL_Texture* bateau1_toucher_text;  
    SDL_Texture* bateau_detruit_text; 
    SDL_Texture* placez_bateau_text;    
    SDL_Texture* eau_text;  
    SDL_Texture* croix_text;
    SDL_Texture* continuer_text;
    SDL_Texture* attaquer_text;
    SDL_Texture* tour_adverse_text;
    SDL_Texture* victoire_text;
    SDL_Texture* defaite_text;
    SDL_Texture* vous_avez_toucher_text;
    SDL_Texture* vous_avez_detruit_text;

    

    SDL_Window * window;
    SDL_Renderer * renderer;
    SDL_Event event;
    Mix_Music *music_fond; 
    Mix_Music *son_gagner;
    Mix_Music *son_perdu;
    Mix_Chunk *touche_son;
    Mix_Chunk *rate_son;
    Mix_Chunk *detruit_son;

};

#endif








