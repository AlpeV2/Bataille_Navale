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

    enum preset{
        PRESET1 = 1,
        PRESET2 = 2,
        PRESET3 = 3
    };

private :


    Jeu_humain JH;
    Jeu_ordi JO;

    ecran e;
    preset p;

    int width;
    int height;
    

    SDL_Surface* fond_menu;
    SDL_Surface* fond_jouer;
    SDL_Surface* fond_quitter;
    SDL_Surface* placement_bat;
    SDL_Surface* placement_menu;
    SDL_Surface* preset1_txt;
    SDL_Surface* preset1_im;
    SDL_Surface* preset2_txt;
    SDL_Surface* preset2_im;
    SDL_Surface* preset3_txt;
    SDL_Surface* preset3_im;
        
    SDL_Texture* Menu_Text;
    SDL_Texture* Jouer_Text;
    SDL_Texture* Quitter_Text;
    SDL_Texture* placement_Text;
    SDL_Texture* placement_menu_text;
    SDL_Texture* preset1_txt_text;
    SDL_Texture* preset1_im_text;
    SDL_Texture* preset2_txt_text;
    SDL_Texture* preset2_im_text;
    SDL_Texture* preset3_txt_text;
    SDL_Texture* preset3_im_text;







    SDL_Window * window;
    SDL_Renderer * renderer;
    SDL_Event event;
    

};

#endif








