#include "b.h"
#include "g_init.h"
#include "m_init.h"

void game_renderColor(struct Game *g);
void game_events(struct Game *g);
void game_updates(struct Game *g);
void game_draw(const struct Game *g);

bool game_new(struct Game **game){
    //heap 
    *game = calloc(1,sizeof(struct Game));
    if(*game == NULL){
        fprintf(stderr,"Error in calloc");
        return false;
    }
    struct Game *g = *game;
    if(!game_init_sdl(g)){
        return false; 
    }
    if(!game_load_media(g)){
        return false; 
    }
    if(!text_new(&g->ftext,g->renderer)){
        return false;
    }
    if(!player_new(&g->player,g->renderer)){
        return false;
    }
    g->is_running=true;
    srand((unsigned)time(NULL));

    return true; 
}

void game_free(struct Game **game){
    if(*game){
        struct Game *g = *game;
        if(g->player){
            player_free(&g->player);
        }
        if(g->ftext){
            text_free(&g->ftext);
        }

        if(g->background){
            SDL_DestroyTexture(g->background);
            g->background = NULL;
        }
        if(g->window){
            SDL_DestroyWindow(g->window);
            g->window = NULL; 
        }
        if(g->renderer){
            SDL_DestroyRenderer(g->renderer);
            g->renderer = NULL;
        }

        TTF_Quit();
        SDL_Quit();
        free(g);
        g= NULL;
        *game = NULL;
    }
}

void game_renderColor(struct Game *g){
    SDL_SetRenderDrawColor(g->renderer,(Uint8)rand()%256,(Uint8)rand()%256,(Uint8)rand()%256,255);

}

void game_events(struct Game *g){
    while(SDL_PollEvent(&g->event)){
        switch (g->event.type){
            case SDL_EVENT_QUIT:
                g->is_running = false;
                    break;
            case SDL_EVENT_KEY_DOWN:
                switch (g->event.key.scancode){
                    case SDL_SCANCODE_ESCAPE:
                        g->is_running=false;
                            break;
                    case SDL_SCANCODE_SPACE:
                        game_renderColor(g);
                        break;
                    default: 
                        break;
                }
                break;
            default:
                break;
        }
    }
}

void game_update(struct Game *g){
    text_update(g->ftext);
    player_update(g->player);
}

void game_draw(const struct Game *g){
   
    SDL_RenderClear(g->renderer);
    SDL_RenderTexture(g->renderer,g->background,NULL,NULL);
    text_draw(g->ftext);
    player_draw(g->player);
    SDL_RenderPresent(g->renderer);
}

void game_run(struct Game *g){
    while(g->is_running){
        game_events(g);
        game_update(g);
        game_draw(g);
        SDL_Delay(16);
    }
}
