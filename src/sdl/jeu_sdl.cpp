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
    indice_bateau = 0;
    init(h,w);
}

void Jeu_sdl::init(unsigned int h, unsigned int w)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "[DEBUG] > %s", SDL_GetError());
        
    }

     if (Mix_OpenAudio(96000, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024) < 0)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur initialisation SDL_mixer : %s", Mix_GetError());
        SDL_Quit();
        
    }
    if (SDL_CreateWindowAndRenderer(h, w, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE, &window, &renderer) < 0)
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


        placement_menu = IMG_Load("data/sea1.jpeg");
        placement_menu_text = SDL_CreateTextureFromSurface(renderer, placement_menu);
        SDL_FreeSurface(placement_menu);


        preset1_im= IMG_Load("data/preset1.png");
        preset1_im_text = SDL_CreateTextureFromSurface(renderer, preset1_im);
        SDL_FreeSurface(preset1_im);


        preset2_im= IMG_Load("data/preset2.png");
        preset2_im_text = SDL_CreateTextureFromSurface(renderer, preset2_im);
        SDL_FreeSurface(preset2_im);

        preset3_im= IMG_Load("data/preset3.png");
        preset3_im_text = SDL_CreateTextureFromSurface(renderer, preset3_im);
        SDL_FreeSurface(preset3_im);

        votre_ter_surface= IMG_Load("data/votre_terrain.png");
        Votre_ter_texte = SDL_CreateTextureFromSurface(renderer, votre_ter_surface);
        SDL_FreeSurface(votre_ter_surface);

        ter_adverse_surface= IMG_Load("data/terrain_adverse.png");
        Terrain_adv_texte = SDL_CreateTextureFromSurface(renderer, ter_adverse_surface);
        SDL_FreeSurface(ter_adverse_surface);


        placez_bateau_surf= IMG_Load("data/placez_bateau.png");
        placez_bateau_text= SDL_CreateTextureFromSurface(renderer, placez_bateau_surf);
        SDL_FreeSurface(placez_bateau_surf);


        bateau1_surf= IMG_Load("data/ship_test.png");
        bateau1_text= SDL_CreateTextureFromSurface(renderer, bateau1_surf);
        SDL_FreeSurface(bateau1_surf);

        bateau1_toucher_surf= IMG_Load("data/bateau1_touche.png");
        bateau1_toucher_text= SDL_CreateTextureFromSurface(renderer, bateau1_toucher_surf);
        SDL_FreeSurface(bateau1_toucher_surf);

        bateau_detruit_surf= IMG_Load("data/bateau_detruit.png");
        bateau_detruit_text= SDL_CreateTextureFromSurface(renderer, bateau_detruit_surf);
        SDL_FreeSurface(bateau_detruit_surf);

        croix_surf= IMG_Load("data/croix.png");
        croix_text= SDL_CreateTextureFromSurface(renderer, croix_surf);
        SDL_FreeSurface(croix_surf);


        

        eau_surf= IMG_Load("data/eau.png");
        eau_text= SDL_CreateTextureFromSurface(renderer, eau_surf);
        SDL_FreeSurface(eau_surf);

        



        music = Mix_LoadMUS("data/Musique_Fond.mp3");

}

void Jeu_sdl::afficher_menu()
{
   
    int taille_x = 0.5*min(width,height);
    int taille_y = (2.0/7.0)*taille_x; 
    int pos_x = (int)(0.5*width - (taille_x/2));
    int pos_y = (int)((2.0/3.0)*height - (taille_y/2));

    // Position et taille du bouton "Jouer"
    SDL_Rect play_rect = { pos_x, pos_y, taille_x, taille_y };

    // Position et taille du bouton "Quitter"
    SDL_Rect quit_rect = {  pos_x, pos_y + (int)(0.2*height), taille_x, taille_y };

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

    Mix_PlayMusic(music,-1);

}

void Jeu_sdl::action_menu(bool &quit)
{
    
    int taille_x = 0.5*min(width,height);
    int taille_y = (2.0/7.0)*taille_x; 
    int pos_x = (int)(0.5*width - (taille_x/2));
    int pos_y = (int)((2.0/3.0)*height - (taille_y/2));

 // Position et taille du bouton "Jouer"
    SDL_Rect play_rect = { pos_x, pos_y, taille_x, taille_y  };

    // Position et taille du bouton "Quitter"
    SDL_Rect quit_rect = { pos_x, pos_y + (int)(0.2*height), taille_x, taille_y  };
     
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
                    e = CHOIX_PRESET;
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



void Jeu_sdl::afficher_choix_preset()
{
    int taille_x = 0.3*min(width,height);
    int taille_y = taille_x; 
    int pos_x = (int)((0.5)*width - (taille_x/2));
    int pos_y = (int)((2.0/3.0)*height - (taille_y/2));


    // Position et taille du bouton "Preset1"
    SDL_Rect set1 = { pos_x - (int)((1.0/3.0)*width), pos_y, taille_x, taille_y };

    // Position et taille du bouton "Preset2"
    SDL_Rect set2 = { pos_x , pos_y, taille_x, taille_y  };

    // Position et taille du bouton "Preset2"
    SDL_Rect set3 = { pos_x + (int)((1.0/3.0)*width), pos_y, taille_x, taille_y  };

    //Effacement de l'écran
    SDL_RenderClear(renderer);

    //Affichage du background du menu
    SDL_RenderCopy(renderer ,Menu_Text, NULL,NULL);
    
    // Affichage des boutons "set"
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &set1);
    SDL_RenderCopy(renderer ,preset1_im_text, NULL, &set1);
    

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_RenderDrawRect(renderer, &set2);
    SDL_RenderCopy(renderer ,preset2_im_text, NULL, &set2);

    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_RenderDrawRect(renderer, &set3);
    SDL_RenderCopy(renderer ,preset3_im_text, NULL, &set3);


    // Rafraîchissement de l'écran
    SDL_RenderPresent(renderer);


}


void Jeu_sdl::action_choix_preset(bool &quit)
{

    int taille_x = 0.4*min(width,height);
    int taille_y = taille_x; 
    int pos_x = (int)((1.0/4.0)*width - (taille_x/2));
    int pos_y = (int)((2.0/3.0)*height - (taille_y/2));


   // Position et taille du bouton "Preset1"
    SDL_Rect set1 = { pos_x, pos_y, taille_x, taille_y };

    // Position et taille du bouton "Preset2"
    SDL_Rect set2 = { pos_x + (int)((1.0/4.0)*width), pos_y, taille_x, taille_y  };

    // Position et taille du bouton "Preset2"
    SDL_Rect set3 = { pos_x + (int)((2.0/4.0)*width), pos_y, taille_x, taille_y  };

    SDL_RenderPresent(renderer);

    switch (event.type) 
    {
        case SDL_QUIT:
            quit = true;
            break;

        case SDL_MOUSEBUTTONDOWN:
            if (event.button.button == SDL_BUTTON_LEFT)
            {
                SDL_Point click_point = { event.button.x, event.button.y };
                if (SDL_PointInRect(&click_point, &set1)) 
                {
                    cout << "preset 1" << endl;
                    preset = 1;
                }

                if (SDL_PointInRect(&click_point, &set2)) 
                {
                    cout << "preset 2" << endl;
                    preset = 2;
                }

                if (SDL_PointInRect(&click_point, &set3)) 
                {
                    cout << "preset 3" << endl;
                    preset = 3;
                }
                JO.set_bateau_preset(preset); //gestion du nombre, de la taille et du placement des bateaux de l'ordinateur
                JH.set_nbr_bateau_via_preset(preset);
           
            e = PLACEMENT_BATEAU;
        }
        break;
    }
}

void Jeu_sdl::afficher_placement_bat()
{    
    SDL_RenderClear(renderer);

    SDL_Rect placez_bateau = {675,50,400,100};

    SDL_RenderCopy(renderer ,placement_menu_text, NULL,NULL);

    SDL_RenderCopy(renderer ,placez_bateau_text, NULL,&placez_bateau);

    //SDL_RenderPresent(renderer);

    afficher_map(JH.get_terrain(),1);
}

void Jeu_sdl::action_placement_bateau(bool &quit)
{
    switch (event.type) 
    {
        case SDL_QUIT:
        quit = true;
        break;
    }

    int taille_x = 0.055*min(width,height);
    int taille_y = taille_x; 
    int pos_x = (int)((0.05)*width - (taille_x/2));
    int pos_y = (int)((0.05*height - (taille_y/2)));

    int taille_map = JH.get_terrain().get_taille_terrain();

    Bateau B;

        for (int i = taille_map; i>0 ; i-- )
        {
            for (int j= 0; j < taille_map; j++) 
            {
                SDL_Rect carre = {pos_x+((i-1)*taille_x),pos_y+(j*taille_y), taille_x, taille_y};
                switch (event.type) 
                {
                    case SDL_QUIT:
                        quit = true;
                        break;

                case SDL_MOUSEBUTTONDOWN:
                    if (event.button.button == SDL_BUTTON_LEFT)
                    {
                        SDL_Point click_point = { event.button.x, event.button.y };
                        if (SDL_PointInRect(&click_point, &carre)) 
                        {
                            int case_y = i-1;
                            int case_x = j;
                            //int case_x = (j) + (0-(j) + taille_map-1-(j));
                            B.set_coord(case_x,case_y);
                            JH.set_bateau_preset_manuelle(preset,indice_bateau,B);
                            if(!JH.mauvais_placement(B) && indice_bateau < JH.get_nombre_bateau())
                            {
                                JH.set_bateau(B);
                                JH.update_map();
                                indice_bateau++;
                                cout << "indice bat : " << indice_bateau<<endl;
                                cout <<"nb bat max: "<<JH.get_nombre_bateau()<<endl;
                            }
                            else
                            {
                                quit = true;
                            }
                            JH.affiche_vector();
                            cout << "case : " << (case_x) << ", "<<(case_y)<< endl;
                        }       
                    }
                    break;
                }
            }
        }
        SDL_RenderPresent(renderer);
}

void Jeu_sdl::afficher_map(const Terrain &map,bool joueur)
{
    int taille_map = map.get_taille_terrain();
    int taille_x = 0.055*min(width,height);
    int taille_y = taille_x; 
    int pos_x = (int)((0.05)*width - (taille_x/2));
    int pos_y = (int)((0.05*height - (taille_y/2)));
    
    for (int i = taille_map; i>0 ; i--) 
    {
        for (int j = 0; j < taille_map; j++) 
        {
            SDL_Rect carre = {pos_x+((i-1)*taille_x),pos_y+(j*taille_y), taille_x, taille_y};
            if(map.get_case(j,i-1) == Terrain::VIDE) 
            {
                    //cout << "case vide en " << i << ", "<<j<<endl;
                    
                    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
                    SDL_RenderDrawRect(renderer, &carre);
                    SDL_RenderCopy(renderer ,eau_text, NULL, &carre);

            }
            if(map.get_case(j,i-1) == Terrain::TIRER) 
            {
                    //cout << "case tirer en " << i << ", "<<j<<endl;

                    SDL_RenderCopy(renderer ,croix_text, NULL,&carre);
                    
            }
            if(map.get_case(j,(i-1))  == Terrain::OCCUPE) 
            {
                //cout << "if occupe :" << i <<", " << j<<  endl;
                if(joueur)
                {    
                    
                    SDL_RenderCopy(renderer ,bateau1_text, NULL, &carre);

                    //SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
                    //SDL_RenderFillRect(renderer, &carre);
                }
                else
                {
                    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
                    SDL_RenderDrawRect(renderer, &carre);
                }
            }
            if(map.get_case(j,(i-1)) == Terrain::TOUCHE)
            {
                //cout << "case touche en " << i << ", "<<j<<endl;
                SDL_RenderCopy(renderer ,bateau1_toucher_text, NULL,&carre);
                
            }
            if(map.get_case(j,(i-1)) == Terrain::DETRUIT)
            {   

                SDL_RenderCopy(renderer ,bateau_detruit_text, NULL,&carre);
                //cout << "case detruit en " << i << ", "<<j<<endl;
            
            } 
                         
        }
    }
    SDL_RenderPresent(renderer);


    /*int msg_taille_x = 0.9*min(width,height);
    int msg_taille_y = (2.0/7.0)*msg_taille_x; 
    int msg_pos_x = (int)(0.5*width - (msg_taille_x/2));
    int msg_pos_y = (int)((0.5)*height - (msg_taille_y/2));

    // Position et taille du bouton "Jouer"
    SDL_Rect Votre_terrain = { msg_pos_x, msg_pos_y, msg_taille_x, msg_taille_y };
    
    if(joueur)
    {
        SDL_RenderCopy(renderer ,Votre_ter_texte, NULL, &Votre_terrain);
    }
    else
    {
        SDL_RenderCopy(renderer ,Terrain_adv_texte, NULL, &Votre_terrain);
    }*/
}



void Jeu_sdl::afficher_jeu()
{
    SDL_GetWindowSize(window, &width, &height);
    switch(e)
    {
        case(MENU):
            afficher_menu();
            break;
        case(CHOIX_PRESET):
            afficher_choix_preset();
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
            break;
        case(CHOIX_PRESET):
            action_choix_preset(quit);
            break;
        case(PLACEMENT_BATEAU):
            action_placement_bateau(quit);
            break;
    }
}

void Jeu_sdl::boucle_jeu()
{
    int taille_map = JH.get_terrain().get_taille_terrain();
    for (int i = taille_map-1; i>=0 ; i--) 
    {
        for (int j = 0; j < taille_map; j++) 
        {
            cout <<JH.get_terrain().get_case(j,i)<<" ";
        }
        cout << endl;
    }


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