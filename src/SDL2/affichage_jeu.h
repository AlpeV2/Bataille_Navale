#ifndef _AFFICHAGE_JEU_H
#define _AFFICHAGE_JEU_H
#include <SDL2/SDL.h>
#include <SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL_mixer.h>
#include <cstdlib>
#include "jeu.h"

using namespace std;


class Image {

    private:
        SDL_Surface *m_surface;
        SDL_Texture *m_texture;

public:
    Image () ;
    ~Image();
    void loadFromFile (const char* filename, SDL_Renderer * renderer);
    void loadFromCurrentSurface (SDL_Renderer * renderer);
    void draw (SDL_Renderer * renderer, int x, int y, int w=-1, int h=-1);
    SDL_Texture * getTexture() const;
    void setSurface(SDL_Surface * surf);
};

class SDLSimple {

private :

	Jeu jeu;

    SDL_Window * window;
    SDL_Renderer * renderer;

    TTF_Font * font;
    Image font_im;
    SDL_Color font_color;

    Mix_Chunk * sound;
    bool withSound;

    Image im_background;
    Image im_bateau;
    Image im_touche;
    Image im_rate;
    Image im_detruit;
    Image im_terrain;


    bool souris;
    bool touche;
public :

    SDLSimple ();
    ~SDLSimple ();
    void sdlBoucle ();
    void sdlAff ();

};

#endif








