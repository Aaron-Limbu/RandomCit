#include "map.h"

bool load_map(struct Game *game){
    game->background = IMG_LoadTexture(game->renderer,"map_image/room.png");
    if(!game->background){
        fprintf(stderr,"Error Loading Background: %s\n",SDL_GetError());
        return false;
    }
    if(!SDL_SetTextureScaleMode(game->background,SDL_SCALEMODE_PIXELART)){
        fprintf(stderr,"ERROR: %s\n",SDL_GetError());
        return false;
    }
    return true;
}