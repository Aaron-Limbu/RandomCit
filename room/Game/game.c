#include "game.h"
#include "init.h"
#include "../map/map.h"
#include "../Character/player.h"

bool game_new(struct Game **game){
    *game = calloc(1,sizeof(struct Game));
    if(*game == NULL){
        fprintf(stderr,"Error allocating memory");
        return false;
    }
    struct Game *g = *game ;
    if(!game_init(g)){
        return false;
    }
    if(!load_map(g)){
        return false;
    }
    if(!load_player(&g->player,g->renderer)){
        return false;
    }
    g->is_running = true;
    return true;
}


void game_draw(struct Game *game){
    SDL_RenderClear(game->renderer);
    SDL_RenderTexture(game->renderer,game->background,NULL,NULL);
    player_draw(game->player);

    SDL_RenderPresent(game->renderer);

}

void game_update(struct Game *game){
    player_texture_update(game->player);
}

void game_run(struct Game *game){
    while(game->is_running){
        game_events(game);
        game_update(game);
        game_draw(game);
        SDL_Delay(16);
    }
}
void game_events(struct Game *game){
    while(SDL_PollEvent(&game->event)){
        switch(game->event.type){
            case SDL_EVENT_QUIT: 
                game->is_running = false;
                break; 
            case SDL_EVENT_KEY_DOWN:
                switch(game->event.key.scancode){
                    case SDL_SCANCODE_ESCAPE:
                        game->is_running = false; 
                        break;
                    default: 
                        break;

                }
            default: 
                break;  

        }
    }
}

void game_free(struct Game **game){
    if(*game){
        struct Game *g = *game;
        if(g->player){
            player_free(&g->player);
        }
        if(g->background){
            SDL_DestroyTexture(g->background);
            g->background = NULL;
        }
        if(g->renderer){
            SDL_DestroyRenderer(g->renderer);
            g->renderer = NULL;
        }
        if(g->window){
            SDL_DestroyWindow(g->window);
            g->window = NULL;
        }
        
        printf("[+] Successfully freed");
        SDL_Quit();
        free(g);
        g=NULL;
        *game = NULL;
    }
}