#ifndef PLAYER_H
#define PLAYER_H

#include "a.h"

struct Player {
    SDL_Renderer *renderer;
    SDL_Texture *image;
    SDL_FRect rect; 
    const bool *keystate; 
};


bool player_new(struct Player **player,SDL_Renderer *render);
void player_draw(const struct Player *p);
void player_update(struct Player *p);
void player_free(struct Player **player);



#endif