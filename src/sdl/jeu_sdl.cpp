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
    tour_ordi = false;
    victoire = false;
    clique = false;
    son_win = false;
    init(h,w);
}

void Jeu_sdl::init(unsigned int h, unsigned int w)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "[DEBUG] > %s", SDL_GetError());
        
    }

     if (Mix_OpenAudio(48000, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024) < 0)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur initialisation SDL_mixer : %s", Mix_GetError());
        SDL_Quit();
        
    }
    if (SDL_CreateWindowAndRenderer(h, w, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE,&window, &renderer) < 0) //SDL_WINDOW_FULLSCREEN_DESKTOP
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "[DEBUG] > %s", SDL_GetError());        
        SDL_Quit(); 
    }

    SDL_GetWindowSize(window, &width, &height);
    cout << "La taille de la fenêtre est : " << w <<" x " << h << endl;

    fond_menu = IMG_Load("data/Fond_menu.jpg");
    Menu_Text = SDL_CreateTextureFromSurface(renderer, fond_menu);
    SDL_FreeSurface(fond_menu);

    //Mix_Chunk* touche_son = Mix_LoadWAV("data/toucher.wav");
    //Mix_PlayChannel(-1,touche_son,0);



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



    continuer_surf= IMG_Load("data/continuer.png");
    continuer_text= SDL_CreateTextureFromSurface(renderer, continuer_surf);
    SDL_FreeSurface(continuer_surf);


    attaquer_surf= IMG_Load("data/attaquer.png");
    attaquer_text= SDL_CreateTextureFromSurface(renderer, attaquer_surf);
    SDL_FreeSurface(attaquer_surf);


    tour_adverse_surf= IMG_Load("data/tour_adversaire.png");
    tour_adverse_text= SDL_CreateTextureFromSurface(renderer, tour_adverse_surf);
    SDL_FreeSurface(tour_adverse_surf);

    victoire_surf= IMG_Load("data/victoire.jpg");
    victoire_text= SDL_CreateTextureFromSurface(renderer, victoire_surf);
    SDL_FreeSurface(victoire_surf);

    defaite_surf= IMG_Load("data/defaite.jpg");
    defaite_text= SDL_CreateTextureFromSurface(renderer, defaite_surf);
    SDL_FreeSurface(defaite_surf);


    defaite_surf= IMG_Load("data/defaite.jpg");
    defaite_text= SDL_CreateTextureFromSurface(renderer, defaite_surf);
    SDL_FreeSurface(defaite_surf);

    

    vous_avez_toucher_surf= IMG_Load("data/bateau_touche_textuel.png");
    vous_avez_toucher_text= SDL_CreateTextureFromSurface(renderer, vous_avez_toucher_surf);
    SDL_FreeSurface(vous_avez_toucher_surf);


    vous_avez_detruit_surf= IMG_Load("data/bateau_detruit_textuel.png");
    vous_avez_detruit_text= SDL_CreateTextureFromSurface(renderer, vous_avez_detruit_surf);
    SDL_FreeSurface(vous_avez_detruit_surf);

    eau_surf= IMG_Load("data/eau2.png");
    eau_text= SDL_CreateTextureFromSurface(renderer, eau_surf);
    SDL_FreeSurface(eau_surf);

    
    music_fond = Mix_LoadMUS("data/Musique_Fond.mp3");
    son_gagner = Mix_LoadMUS("data/son_gagner.wav");
    son_perdu = Mix_LoadMUS("data/son_perdu.wav");

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    taille_map = JH.get_terrain().get_taille_terrain();
}


void Jeu_sdl::afficher_menu()
{
    int taille_x_menu = 0.5*min(width,height);
    int taille_y_menu = (2.0/7.0)*taille_x_menu; 
    int pos_x_menu = (int)(0.5*width - (taille_x_menu/2));
    int pos_y_menu = (int)((2.0/3.0)*height - (taille_y_menu/2));

    // Position et taille du bouton "Jouer"
    SDL_Rect play_rect = { pos_x_menu, pos_y_menu, taille_x_menu, taille_y_menu };

    // Position et taille du bouton "Quitter"
    SDL_Rect quit_rect = {  pos_x_menu, pos_y_menu + (int)(0.2*height), taille_x_menu, taille_y_menu };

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

    Mix_PlayMusic(music_fond,-1);
    Mix_VolumeMusic(MIX_MAX_VOLUME / 8);

    
}

void Jeu_sdl::action_menu(bool &quit)
{
    int taille_x_menu = 0.5*min(width,height);
    int taille_y_menu = (2.0/7.0)*taille_x_menu; 
    int pos_x_menu = (int)(0.5*width - (taille_x_menu/2));
    int pos_y_menu = (int)((2.0/3.0)*height - (taille_y_menu/2));

    // Position et taille du bouton "Jouer"
    SDL_Rect play_rect = {pos_x_menu, pos_y_menu, taille_x_menu, taille_y_menu};

    // Position et taille du bouton "Quitter"
    SDL_Rect quit_rect = {pos_x_menu, pos_y_menu + (int)(0.2*height), taille_x_menu, taille_y_menu};
     
    while(SDL_PollEvent(&event))
    {     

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
                        cout<<"Bouton Jouer cliqué";
                        Mix_Chunk* bouton_son = Mix_LoadWAV("data/son_menu.wav");
                        Mix_PlayChannel(-1,bouton_son,0);

                        e = CHOIX_PRESET;
                        //e = FIN_JEU;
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
}

void Jeu_sdl::afficher_choix_preset()
{
    int taille_x_preset = 0.3*min(width,height);
    int taille_y_preset = taille_x_preset; 
    int pos_x_preset = (int)((0.5)*width - (taille_x_preset/2));
    int pos_y_preset = (int)((2.0/3.0)*height - (taille_y_preset/2));

    // Position et taille du bouton "Preset1"
    SDL_Rect set1 = { pos_x_preset - (int)((1.0/3.0)*width), pos_y_preset, taille_x_preset, taille_y_preset};

    // Position et taille du bouton "Preset2"
    SDL_Rect set2 = { pos_x_preset , pos_y_preset, taille_x_preset, taille_y_preset};

    // Position et taille du bouton "Preset2"
    SDL_Rect set3 = { pos_x_preset + (int)((1.0/3.0)*width), pos_y_preset, taille_x_preset, taille_y_preset};

    //Effacement de l'écran
    SDL_RenderClear(renderer);

    //Affichage du background du menu
    SDL_RenderCopy(renderer ,Menu_Text, NULL,NULL);
    
    // Affichage des boutons "set"
    //SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    //SDL_RenderDrawRect(renderer, &set1);
    SDL_RenderCopy(renderer ,preset1_im_text, NULL, &set1);
    

    //SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    //SDL_RenderDrawRect(renderer, &set2);
    SDL_RenderCopy(renderer ,preset2_im_text, NULL, &set2);

   //SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    //SDL_RenderDrawRect(renderer, &set3);
    SDL_RenderCopy(renderer ,preset3_im_text, NULL, &set3);

    // Rafraîchissement de l'écran
    SDL_RenderPresent(renderer);


}


void Jeu_sdl::action_choix_preset(bool &quit)
{
    int taille_x_preset = 0.3*min(width,height);
    int taille_y_preset = taille_x_preset; 
    int pos_x_preset = (int)((0.5)*width - (taille_x_preset/2));
    int pos_y_preset = (int)((2.0/3.0)*height - (taille_y_preset/2));


    // Position et taille du bouton "Preset1"
    SDL_Rect set1 = { pos_x_preset - (int)((1.0/3.0)*width), pos_y_preset, taille_x_preset, taille_y_preset};

    // Position et taille du bouton "Preset2"
    SDL_Rect set2 = { pos_x_preset , pos_y_preset, taille_x_preset, taille_y_preset};

    // Position et taille du bouton "Preset2"
    SDL_Rect set3 = { pos_x_preset + (int)((1.0/3.0)*width), pos_y_preset, taille_x_preset, taille_y_preset};

    SDL_RenderPresent(renderer);
    while(SDL_PollEvent(&event))
    {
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

                        Mix_Chunk* bouton_son = Mix_LoadWAV("data/son_menu.wav");
                        Mix_PlayChannel(-1,bouton_son,0);
                        cout << "preset 1" << endl;
                        preset = 1;
                        e = PLACEMENT_BATEAU;
                    }

                    if (SDL_PointInRect(&click_point, &set2)) 
                    {   
                        Mix_Chunk* bouton_son = Mix_LoadWAV("data/son_menu.wav");
                        Mix_PlayChannel(-1,bouton_son,0);
                        
                        cout << "preset 2" << endl;
                        preset = 2;
                        e = PLACEMENT_BATEAU;
                    }

                    if (SDL_PointInRect(&click_point, &set3)) 
                    {   
                        Mix_Chunk* bouton_son = Mix_LoadWAV("data/son_menu.wav");
                        Mix_PlayChannel(-1,bouton_son,0);
                        cout << "preset 3" << endl;
                        preset = 3;
                        e = PLACEMENT_BATEAU;
                    }
                    JO.set_bateau_preset(preset); //gestion du nombre, de la taille et du placement des bateaux de l'ordinateur
                    JH.set_nbr_bateau_via_preset(preset);
                }
                break;
        }
    }
}

void Jeu_sdl::afficher_placement_bat()
{   
    SDL_RenderClear(renderer);

    SDL_Rect placez_bateau = {pos_x_panneau,pos_y_panneau,taille_x_panneau,taille_y_panneau};

    SDL_RenderCopy(renderer ,placement_menu_text, NULL,NULL);

    SDL_RenderCopy(renderer ,placez_bateau_text, NULL,&placez_bateau);

    SDL_Rect continuer = {pos_x_panneau,pos_y_panneau+200,taille_x_panneau,taille_y_panneau};

    Bateau B;
    JH.set_bateau_preset_manuelle(preset,indice_bateau,B);

    for(int i = 0;(unsigned int)i<B.get_longueur();i++)
    {
        for(int j = 0;(unsigned int)j<B.get_largeur();j++)
        {
            SDL_Rect carre = {width - (10 + (pos_x+(i*taille_x))),pos_y+(j*taille_y), taille_x, taille_y};
            if(indice_bateau < JH.get_nombre_bateau())
            {
                SDL_RenderCopy(renderer ,bateau1_text, NULL, &carre);
            }
            else
            {
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
                SDL_RenderFillRect(renderer, &carre);
            }
        }
    }

    if(indice_bateau == JH.get_nombre_bateau())
    {
        SDL_RenderCopy(renderer ,continuer_text, NULL,&continuer); 
    }

    afficher_map(JH.get_terrain(),1);
}


void Jeu_sdl::action_placement_bateau(bool &quit)
{
    SDL_Rect continuer = {pos_x_panneau,pos_y_panneau+200,taille_x_panneau,taille_y_panneau};
    while(SDL_PollEvent(&event))
    {
        switch (event.type) 
        {
            case SDL_QUIT:
                quit = true;
                break;

            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_LEFT)
                {
                    for (int i = taille_map; i>0 ; i-- )
                    {
                        for (int j= 0; j < taille_map; j++) 
                        {
                            SDL_Rect carre = {pos_x+((i-1)*taille_x),pos_y+(j*taille_y), taille_x, taille_y};
                            SDL_Point click_point = { event.button.x, event.button.y };
                            if (SDL_PointInRect(&click_point, &carre)&& indice_bateau < JH.get_nombre_bateau()) 
                            {
                                Bateau B;
                                int case_y = i-1;
                                int case_x = j;
                                B.set_coord(case_x,case_y);
                                JH.set_bateau_preset_manuelle(preset,indice_bateau,B);
                                if(!JH.mauvais_placement(B) && indice_bateau < JH.get_nombre_bateau())
                                {
                                    JH.set_bateau(B);
                                    JH.update_map();
                                    indice_bateau++;
                                }
                                cout << "case : " << (case_x) << ", "<<(case_y)<< endl;
                            }
                            if(SDL_PointInRect(&click_point, &continuer)&&indice_bateau == JH.get_nombre_bateau())
                            {
                                e = ATTAQUE;
                            }             
                        }
                        
                    }
                }
                break;
        }
    }

}

void Jeu_sdl::afficher_map(const Terrain &map,bool joueur)
{

    int msg_taille_y = 0.055*min(width,height); 
    int msg_taille_x = 5*msg_taille_y;
    int msg_pos_x = (int)(0.125*width - (msg_taille_x/2));
    int msg_pos_y = (int)((0.04)*height - (msg_taille_y/2));
    //Mix_Music *touche_son = Mix_LoadMUS("data/toucher.wav");

    // Position et taille du bouton "Jouer"
    SDL_Rect Votre_terrain = { msg_pos_x, msg_pos_y, msg_taille_x, msg_taille_y };
    //SDL_Rect Touche = { 650, 50,200,150 };
    
    if(joueur)
    {
        SDL_RenderCopy(renderer ,Votre_ter_texte, NULL, &Votre_terrain);
    }
    else
    {
        SDL_RenderCopy(renderer ,Terrain_adv_texte, NULL, &Votre_terrain);
    }

    for (int i = taille_map; i>0 ; i--) 
    {
        for (int j = 0; j < taille_map; j++) 
        {
            SDL_Rect carre = {pos_x+((i-1)*taille_x),pos_y+(j*taille_y), taille_x, taille_y};
            if(map.get_case(j,i-1) == Terrain::VIDE) 
            {
                //cout << "case vide en " << i << ", "<<j<<endl;
                if(joueur)
                {
                    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
                    SDL_RenderDrawRect(renderer, &carre);
                    SDL_RenderCopy(renderer ,eau_text, NULL, &carre);
                }else
                {
                    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                    SDL_RenderDrawRect(renderer, &carre);
                    SDL_RenderCopy(renderer ,eau_text, NULL, &carre);
                }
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
                    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                    SDL_RenderDrawRect(renderer, &carre);
                    //SDL_RenderCopy(renderer ,eau_text, NULL, &carre);
                }
            }
            if(map.get_case(j,(i-1)) == Terrain::TOUCHE)
            {
                //cout << "case touche en " << i << ", "<<j<<endl;
                SDL_RenderCopy(renderer ,bateau1_toucher_text, NULL,&carre);
                
                //SDL_RenderCopy(renderer ,vous_avez_toucher_text, NULL,&Touche);
                
            }
            if(map.get_case(j,(i-1)) == Terrain::DETRUIT)
            {   

                SDL_RenderCopy(renderer ,bateau_detruit_text, NULL,&carre);
                //cout << "case detruit en " << i << ", "<<j<<endl;
            
            } 
                         
        }
    }
    SDL_RenderPresent(renderer);
}


void Jeu_sdl::afficher_tour_attaque()
{
    SDL_RenderClear(renderer);

    SDL_Rect attaquez = {pos_x_panneau,pos_y_panneau,taille_x_panneau,taille_y_panneau};

    SDL_Rect continuer = {pos_x_panneau,pos_y_panneau+200,taille_x_panneau,taille_y_panneau};

    SDL_RenderCopy(renderer ,placement_menu_text, NULL,NULL);

    SDL_RenderCopy(renderer ,attaquer_text, NULL,&attaquez);

    if(clique)
    {
        SDL_RenderCopy(renderer ,continuer_text, NULL,&continuer);     
    }
    
    afficher_map(JO.get_terrain(),0);
}

void Jeu_sdl::action_tour_attaque(bool &quit)
{
    SDL_Rect continuer = {pos_x_panneau,pos_y_panneau+200,taille_x_panneau,taille_y_panneau};
    Attaque A;

   
  
    
    while(SDL_PollEvent(&event))
    {
        if(JO.perdu())
        {   
          
            if(!son_win)
            {    
                Mix_HaltMusic();
                son_win = true;
                Mix_PlayMusic(son_gagner,0);
            }
            victoire = true;
            e = FIN_JEU;
        }
        switch (event.type) 
        {
            case SDL_QUIT:
                quit = true;
                break;

            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_LEFT)
                {
                    cout << "clique" << endl;
                    cout << event.button.x<<" "<<event.button.y<<endl;
                    for (int i = taille_map; i>0 ; i-- )
                    {   
                        for (int j= 0; j < taille_map; j++) 
                        {
                            SDL_Rect carre = {pos_x+((i-1)*taille_x),pos_y+(j*taille_y), taille_x, taille_y};
                            SDL_Point click_point = { event.button.x, event.button.y };
                            if (SDL_PointInRect(&click_point, &carre) && !clique) 
                            {
                                int case_y = i-1;
                                int case_x = j;
                                //int case_x = (j) + (0-(j) + taille_map-1-(j));
                                A.set_attaque(case_x,case_y);
                                if(!JH.mauvaise_attaque(A,JO))
                                {
                                    
                                    
                                    JH.attaquer(A);
                                    JH.action_humain(JO);
                                    if(JO.get_terrain().get_case(case_x,case_y)== Terrain::TOUCHE )
                                    {
                                        Mix_Chunk* toucher_son = Mix_LoadWAV("data/toucher.wav");
                                        Mix_PlayChannel(-1,toucher_son,0);
                                    }

                                    if(JO.get_terrain().get_case(case_x,case_y)== Terrain::TIRER )
                                    {
                                        Mix_Chunk* plouf_son = Mix_LoadWAV("data/toucher.wav");
                                        Mix_PlayChannel(-1,plouf_son,0);
                                    }

                                    if(JO.get_terrain().get_case(case_x,case_y)== Terrain::DETRUIT )
                                    {
                                        Mix_Chunk* plouf_son = Mix_LoadWAV("data/toucher.wav");
                                        Mix_PlayChannel(-1,plouf_son,0);
                                    }

                                    tour_ordi = true;
                                    clique = true;
                                    break;
                                }

                            
                                cout << "case : " << (case_x) << ", "<<(case_y)<< endl;
                            }
                            if (SDL_PointInRect(&click_point, &continuer)&&clique)
                            {   
                                clique = false;
                                e = DEFENSE;
                            }
                        }
                        
                    }
                }
                break;
            }
        }
            SDL_RenderPresent(renderer);
}




void Jeu_sdl::afficher_tour_defendre()
{
    SDL_RenderClear(renderer);

    SDL_Rect tour_adverse = {pos_x_panneau,pos_y_panneau,taille_x_panneau,taille_y_panneau};
    SDL_Rect continuer = {pos_x_panneau,pos_y_panneau+200,taille_x_panneau,taille_y_panneau};

    SDL_RenderCopy(renderer ,placement_menu_text, NULL,NULL);

    SDL_RenderCopy(renderer ,tour_adverse_text, NULL,&tour_adverse);

    SDL_RenderCopy(renderer ,continuer_text, NULL,&continuer);

    afficher_map(JH.get_terrain(),1);
}

void Jeu_sdl::action_tour_defendre(bool &quit)
{
    SDL_Rect continuer = {pos_x_panneau,pos_y_panneau+200,taille_x_panneau,taille_y_panneau};
    if(tour_ordi)
    {
        JO.action_ordi(JH);
        tour_ordi = false;
    }


    while(SDL_PollEvent(&event))
    {       
        if(JH.perdu())
        {   
            
            if(!son_win)
                {   
                    Mix_HaltMusic();
                    son_win = true;
                    Mix_PlayMusic(son_perdu,0);
                }
            victoire = false;
            e = FIN_JEU;
        }
        switch (event.type) 
        {
            case SDL_QUIT:
                quit = true;
                break;
            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_LEFT)
                {
                    SDL_Point click_point = { event.button.x, event.button.y };
                    if (SDL_PointInRect(&click_point, &continuer))
                    {   
                        
                        e = ATTAQUE;
                        
                    }
                }
                break;
        }
    }
}

void Jeu_sdl::afficher_fin_jeu()
{   
   
    if(victoire)
    {   
        SDL_RenderCopy(renderer ,victoire_text, NULL,NULL); 
    }

    else
    {   
        SDL_RenderCopy(renderer ,defaite_text, NULL,NULL);
    }

    int taille_x_menu = 0.5*min(width,height);
    int taille_y_menu = (2.0/7.0)*taille_x_menu; 
    int pos_x_menu = (int)(0.5*width - (taille_x_menu/2));
    int pos_y_menu = (int)((2.0/3.0)*height - (taille_y_menu/2));

    SDL_Rect quit_rect = {  pos_x_menu, pos_y_menu + (int)(0.2*height), taille_x_menu, taille_y_menu };

    SDL_RenderCopy(renderer ,Quitter_Text, NULL, &quit_rect);

    SDL_RenderPresent(renderer);
}


void Jeu_sdl::action_fin_jeu(bool &quit)
{
    int taille_x_menu = 0.5*min(width,height);
    int taille_y_menu = (2.0/7.0)*taille_x_menu; 
    int pos_x_menu = (int)(0.5*width - (taille_x_menu/2));
    int pos_y_menu = (int)((2.0/3.0)*height - (taille_y_menu/2));

    SDL_Rect quit_rect = {pos_x_menu, pos_y_menu + (int)(0.2*height), taille_x_menu, taille_y_menu};
     
    while(SDL_PollEvent(&event))
    {
        switch (event.type) 
        {
            case SDL_QUIT:
                quit = true;
                break;
            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_LEFT)
                {
                    SDL_Point click_point = { event.button.x, event.button.y };
                    if (SDL_PointInRect(&click_point, &quit_rect))
                    {
                        quit = true;
                    }
                }
                break;
        }
    }
}


void Jeu_sdl::afficher_jeu()
{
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
        case(ATTAQUE):
            afficher_tour_attaque();
            break;
        case(DEFENSE):
            afficher_tour_defendre();
            break;
        case(FIN_JEU):
            afficher_fin_jeu();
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
        case(ATTAQUE):
            action_tour_attaque(quit);
            break;
        case(DEFENSE):
            action_tour_defendre(quit);
            break;
        case(FIN_JEU):
            action_fin_jeu(quit);
            break;
    }
}

void Jeu_sdl::boucle_jeu()
{
    bool quit = false;
    do 
    {   
        SDL_GetWindowSize(window, &width, &height);
        taille_x = 0.055*min(width,height);
        taille_y = taille_x; 
        pos_x = (int)((0.05)*width - (taille_x/2));
        pos_y = (int)((0.1)*height - (taille_y/2));

        taille_x_panneau = 8*taille_x;
        taille_y_panneau = (1.0/8.0)*taille_x_panneau; 
        pos_x_panneau = (int)((8.5/10.0)*width - (taille_x_panneau/2));
        pos_y_panneau = (int)((0.05*height - (taille_y_panneau/2)));

        evenement_jeu(quit);
        afficher_jeu();
    }while (!quit);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    Mix_CloseAudio();
    SDL_Quit();
}