#ifndef JEU_SDL_H
#define JEU_SDL_H
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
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
    
    void action_placement_bateau(bool &quit);
    void afficher_placement_bat();
    
    enum ecran {
        MENU=0,
        PLACEMENT_BATEAU=1,
        //ATTAQUE=2,
        //DEFENSE=3,
        //FIN_JEU=4
    };

private :

    ecran e;

    int width;
    int height;

    SDL_Surface* fond_menu;
    SDL_Surface* fond_jouer;
    SDL_Surface* fond_quitter;
    SDL_Surface* placement_bat;
        
    SDL_Texture* Menu_Text;
    SDL_Texture* Jouer_Text;
    SDL_Texture* Quitter_Text;
    SDL_Texture* placement_Text;




    SDL_Window * window;
    SDL_Renderer * renderer;
    SDL_Event event;
    

};

#endif








