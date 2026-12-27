#include "g_init.h"

bool game_init_sdl(struct Game *g){
    if(!TTF_Init()){
        fprintf(stderr,"ERror initializing TTF: %s\n",SDL_GetError());
        return false;
    }
    if(!SDL_Init(SDL_FLAGS)){
        fprintf(stderr,"Error Initializing SDL3: %s\n",SDL_GetError());
        return false; 
    }
    g->window = SDL_CreateWindow(title,wwidht,wheight,SDL_WINDOW_RESIZABLE);
    if(!g->window){
        fprintf(stderr,"Error creating window: %s\n",SDL_GetError());
        return false; 
    }

    g->renderer = SDL_CreateRenderer(g->window,NULL);
    if(!g->renderer){
        fprintf(stderr,"Error starting renderer: %s\n",SDL_GetError());
        return false ;
    }
    // SDL_Surface *icon = IMG_Load("iwin.jpeg");
    // if(!icon){
    //     fprintf(stderr,"Error loading surface: %s\n",SDL_GetError());
    //     return false;
    // }
    // if(!SDL_SetWindowIcon(g->window,icon)){
    //     fprintf(stderr,"Error setting window icon: %s\n",SDL_GetError());
    //     SDL_DestroySurface(icon);
    //     return false;
    // }
    // SDL_DestroySurface(icon);
    return true; 
}