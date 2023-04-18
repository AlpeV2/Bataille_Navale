#include <cassert>
#include <time.h>
#include "affichage_jeu.h"
#include <stdlib.h>

#include <iostream>

using namespace std;


Affichage_jeu::Affichage_jeu(unsigned int h, unsigned int w)
{
    window = nullptr;
    renderer = nullptr;
    init(h,w);
}

void Affichage_jeu::init(unsigned int h, unsigned int w)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "[DEBUG] > %s", SDL_GetError());
        
    }
    if (SDL_CreateWindowAndRenderer(h, w, SDL_WINDOW_SHOWN, &window, &renderer) < 0)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "[DEBUG] > %s", SDL_GetError());        
        SDL_Quit(); 
    }

        fond_menu = IMG_Load("data/Fond_menu.jpg");
        Menu_Text = SDL_CreateTextureFromSurface(renderer, fond_menu);
        SDL_FreeSurface(fond_menu);



        fond_jouer = IMG_Load("data/menu_jouer.png");
        Jouer_Text = SDL_CreateTextureFromSurface(renderer, fond_jouer);
        SDL_FreeSurface(fond_jouer);


        

        fond_quitter = IMG_Load("data/menu_quitter.png");
        Quitter_Text = SDL_CreateTextureFromSurface(renderer, fond_quitter);
        SDL_FreeSurface(fond_quitter);



}

void Affichage_jeu::boucle_jeu()
{
    bool menu = true;
    do 
    {
        afficher_menu(menu);
    }while(menu);

    /*bool fini = false;
    do
    {
        afficher_jeu(fini);
    }while(!fini)*/
    

}
void Affichage_jeu::afficher_menu(bool &menu)
{
    // Position et taille du bouton "Jouer"
     SDL_Rect play_rect = { 175, 250, 450, 200 };

    // Position et taille du bouton "Quitter"
    SDL_Rect quit_rect = { 175, 350, 450, 200 };
    SDL_Rect quit_rect_image = { 175, 350, 450, 200 };

    bool quit = false;
    SDL_Event event;

    while (!quit) {
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    quit = true;
                    break;

                case SDL_MOUSEBUTTONDOWN:
                    if (event.button.button == SDL_BUTTON_LEFT) {
                        // Création d'un point à partir des coordonnées du clic de la souris
                        SDL_Point click_point = { event.button.x, event.button.y };

                        // Vérification si le clic est sur le bouton "Jouer"
                        if (SDL_PointInRect(&click_point, &play_rect)) {
                            // Action à effectuer lorsque le bouton "Jouer" est cliqué
                            printf("Bouton Jouer cliqué !\n");
                            menu = false;
                            quit = true;
                        }

                        // Vérification si le clic est sur le bouton "Quitter"
                        if (SDL_PointInRect(&click_point, &quit_rect)) {
                            // Action à effectuer lorsque le bouton "Quitter" est cliqué
                            quit = true;
                        }
                    }
                    break;
            }
        }
         // Effacement de l'écran
        SDL_RenderClear(renderer);
        


        //Affichage du background du menu
        SDL_RenderCopy(renderer ,Menu_Text, NULL,NULL);
    

        // Affichage du bouton "Jouer"
        //SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        //SDL_RenderFillRect(renderer, &play_rect);
        SDL_RenderCopy(renderer ,Jouer_Text, NULL, &play_rect);
        
        

        // Affichage du bouton "Quitter"
        //SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        //SDL_RenderFillRect(renderer, &quit_rect);
        
        SDL_RenderCopy(renderer ,Quitter_Text, NULL, &quit_rect);


        // Rafraîchissement de l'écran
        SDL_RenderPresent(renderer);
        

        //
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Affichage_jeu::afficher_jeu(bool &fini)
{
    //afficher_terrainH();
   // afficher_terrainO();    
}


