#ifndef PLAYER_H
#define PLAYER_H

#include "../Game/game.h"

struct Player {
    SDL_Texture *texture;
    SDL_FRect player_rect;
    SDL_Renderer *player_renderer;
    SDL_Event event;
    const bool *keystate ;
    int anim_col;
    int anim_row;
    int anim_timer;
};


bool load_player(struct Player **player,SDL_Renderer *player_renderer);
void player_draw(struct Player *player);
void player_free(struct Player **player);
void player_texture_update(struct Player *player);

#define PLAYER_SIZE 128

#endif