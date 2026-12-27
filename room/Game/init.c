#include "init.h"

bool game_init(struct Game *game){
    if(!SDL_Init(SDL_FLAGS)){
        fprintf(stderr,"Error Starting SDL3: %s\n",SDL_GetError());
        return false;
    }
    game->window = SDL_CreateWindow(APP_TITLE,WINDOW_WIDTH,WINDOW_HEIGHT,0);
    if(!game->window){
        fprintf(stderr,"Error Starting: %s\n",SDL_GetError()); 
        return false; 
    }
    game->renderer = SDL_CreateRenderer(game->window,NULL); 
    if(!game->renderer){
        fprintf(stderr,"Error Starting: %s\n",SDL_GetError());
        return false; 
    }
    return true; 
}
