#ifndef PLAYER_H
#define PLAYER_H

#include "../Game/game.h"

struct Player {
    SDL_Texture *texture;
    SDL_FRect *player_rect;
    SDL_Renderer *player_renderer;
    float x; 
    float y; 
};


bool load_player(struct Player **player,SDL_Renderer *player_renderer);

#endif