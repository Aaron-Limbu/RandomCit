#include "m_init.h"

bool game_load_media(struct Game *g){
    g->background = IMG_LoadTexture(g->renderer,"yui.jpeg");
    if(!g->background){
        fprintf(stderr,"Error loading Yui: %s\n",SDL_GetError());
        return false;
    }


    return true;
}