#ifndef GAME_H
#define GAME_H

#include "../main.h"
#include "../Character/player.h"

struct Game {
    SDL_Window *window; 
    SDL_Renderer *renderer;
    SDL_Texture *background; 
    SDL_Event event ; 
    struct Player *player;
    bool is_running;
};

bool game_new(struct Game **game);
void game_run(struct Game *game);
void game_draw(struct Game *game);
void game_free(struct Game **game);
void game_events(struct Game *game);
void game_updates();


#endif