#include "player.h"

bool load_player(struct Player **player, SDL_Renderer *player_renderer){
    *player = calloc(1,sizeof(struct Player));
    if(*player == NULL){
        return false; 
    }
    struct Player *p = *player; 
    
    return true;
}