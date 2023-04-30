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
    
    enum ecran {
        MENU=0,
        CHOIX_PRESET=1,
        PLACEMENT_BATEAU=2,
        //ATTAQUE=3,
        //DEFENSE=4,
        //FIN_JEU=5
    };

private :


    Jeu_humain JH;
    Jeu_ordi JO;

    ecran e;
    int preset;

    int width;
    int height;

    unsigned int indice_bateau;
    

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
    






    SDL_Window * window;
    SDL_Renderer * renderer;
    SDL_Event event;
    Mix_Music *music;

};

#endif








