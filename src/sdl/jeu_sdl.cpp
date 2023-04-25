#include <cassert>
#include <time.h>
#include "jeu_sdl.h"
#include <stdlib.h>

#include <iostream>

using namespace std;


Jeu_sdl::Jeu_sdl(unsigned int h, unsigned int w)
{
    e = MENU;
    window = nullptr;
    renderer = nullptr;
    init(h,w);
}

void Jeu_sdl::init(unsigned int h, unsigned int w)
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

    SDL_GetWindowSize(window, &width, &height);
    cout << "La taille de la fenêtre est : " << w <<" x " << h << endl;

        fond_menu = IMG_Load("data/Fond_menu.jpg");
        Menu_Text = SDL_CreateTextureFromSurface(renderer, fond_menu);
        SDL_FreeSurface(fond_menu);



        fond_jouer = IMG_Load("data/menu_jouer.png");
        Jouer_Text = SDL_CreateTextureFromSurface(renderer, fond_jouer);
        SDL_FreeSurface(fond_jouer);


        

        fond_quitter = IMG_Load("data/menu_quitter.png");
        Quitter_Text = SDL_CreateTextureFromSurface(renderer, fond_quitter);
        SDL_FreeSurface(fond_quitter);



        placement_bat = IMG_Load("data/ship.png");
        placement_Text = SDL_CreateTextureFromSurface(renderer, placement_bat);
        SDL_FreeSurface(placement_bat);



}

void Jeu_sdl::afficher_menu()
{
    // Position et taille du bouton "Jouer"
    SDL_Rect play_rect = { 0.5*width - 225, (2.0/3.0)*height - 100, 450, 200 };

    // Position et taille du bouton "Quitter"
    SDL_Rect quit_rect = { 0.5*width - 225, (2.0/3.0)*height + 50, 450, 200 };

    //Effacement de l'écran
    SDL_RenderClear(renderer);

    //Affichage du background du menu
    SDL_RenderCopy(renderer ,Menu_Text, NULL,NULL);
    

    // Affichage du bouton "Jouer"
    //SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    //SDL_RenderDrawRect(renderer, &play_rect);
    SDL_RenderCopy(renderer ,Jouer_Text, NULL, &play_rect);
        
    // Affichage du bouton "Quitter"
    //SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    //SDL_RenderDrawRect(renderer, &quit_rect);    
    SDL_RenderCopy(renderer ,Quitter_Text, NULL, &quit_rect);

    // Rafraîchissement de l'écran
    SDL_RenderPresent(renderer);

}

void Jeu_sdl::action_menu(bool &quit)
{

 // Position et taille du bouton "Jouer"
    SDL_Rect play_rect = { 0.5*width - 225, (2.0/3.0)*height - 25, 450, 50 };

    // Position et taille du bouton "Quitter"
    SDL_Rect quit_rect = { 0.5*width - 225, (2.0/3.0)*height + 125, 450, 50 };
     
    // Rafraîchissement de l'écran
    SDL_RenderPresent(renderer);

    switch (event.type) 
    {
        case SDL_QUIT:
        quit = true;
        break;
    case SDL_MOUSEBUTTONDOWN:
        if (event.button.button == SDL_BUTTON_LEFT)
        {
            // Création d'un point à partir des coordonnées du clic de la souris
            SDL_Point click_point = { event.button.x, event.button.y };
            // Vérification si le clic est sur le bouton "Jouer"
            if (SDL_PointInRect(&click_point, &play_rect)) 
            {
                // Action à effectuer lorsque le bouton "Jouer" est cliqué
                printf("Bouton Jouer cliqué !\n");
                e = PLACEMENT_BATEAU;
            }

            // Vérification si le clic est sur le bouton "Quitter"
            if (SDL_PointInRect(&click_point, &quit_rect))
            {
                // Action à effectuer lorsque le bouton "Quitter" est cliqué
                quit = true;
            }
        }
        break;
    }
}

void Jeu_sdl::afficher_placement_bat()
{
    //Effacement de l'écran
    SDL_RenderClear(renderer);

    SDL_RenderCopy(renderer ,placement_Text, NULL,NULL);

     // Rafraîchissement de l'écran
    SDL_RenderPresent(renderer);
}

void Jeu_sdl::action_placement_bateau(bool &quit)
{
    switch (event.type) 
    {
        case SDL_QUIT:
        quit = true;
        break;
    }
    //TODO
}

void Jeu_sdl::afficher_jeu()
{
    switch(e)
    {
        case(MENU):
            afficher_menu();
            break;
        case(PLACEMENT_BATEAU):
            afficher_placement_bat();
            break;
    }

}

void Jeu_sdl::evenement_jeu(bool &quit)
{
    switch(e)
    {
        case(MENU):
            action_menu(quit);
        case(PLACEMENT_BATEAU):
            action_placement_bateau(quit);
    }

}

void Jeu_sdl::boucle_jeu()
{
    bool quit = false;
    do 
    {
        while (SDL_PollEvent(&event))
        {
            evenement_jeu(quit);
        }
        afficher_jeu();
    }while (!quit);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}