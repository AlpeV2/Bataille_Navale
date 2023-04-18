#ifndef _AFFICHAGE_JEU_H
#define _AFFICHAGE_JEU_H
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <cstdlib>

using namespace std;

class Affichage_jeu{

public :

    Affichage_jeu(unsigned int h, unsigned int w);
    void init(unsigned int h, unsigned int w);
    void boucle_jeu();
    void afficher_menu(bool &menu);
    void afficher_jeu(bool &fini);



private :

    SDL_Surface* fond_menu;
    SDL_Surface* fond_jouer;
    SDL_Surface* fond_quitter;
    SDL_Texture* Menu_Text;
    SDL_Texture* Jouer_Text;
    SDL_Texture* Quitter_Text;
    SDL_Window * window;
    SDL_Renderer * renderer;
    

};

#endif








