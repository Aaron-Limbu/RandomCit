#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>


#define SDL_FLAGS SDL_INIT_VIDEO

#define title "test"
#define wheight 800
#define wwidht 600

struct Game {
    SDL_Window *window; 
    SDL_Renderer *renderer; 
    SDL_Texture *background;
    SDL_Event event;
    bool is_running;
};

bool game_init_sdl(struct Game *g); 
void game_free(struct Game **game);
void game_run(struct Game *g);
void game_events(struct Game *g);
void game_draw(struct Game *g);
bool game_new(struct Game **game);

bool game_init_sdl(struct Game *g){
    if(!SDL_Init(SDL_FLAGS)){
        fprintf(stderr,"Error Initializing SDL3: %s\n",SDL_GetError());
        return false; 
    }
    g->window = SDL_CreateWindow(title,wheight,wwidht,0);
    if(!g->window){
        fprintf(stderr,"Error creating window: %s\n",SDL_GetError());
        return false; 
    }

    g->renderer = SDL_CreateRenderer(g->window,NULL);
    if(!g->renderer){
        fprintf(stderr,"Error starting renderer: %s\n",SDL_GetError());
        return false ;
    }
    SDL_Surface *icon = IMG_Load("iwin.jpeg");
    if(!icon){
        fprintf(stderr,"Error loading surface: %s\n",SDL_GetError());
        return false;
    }
    if(SDL_SetWindowIcon(g->window,icon)){
        fprintf(stderr,"Error setting window icon: %s\n",SDL_GetError());
        SDL_DestroySurface(icon);
        return false;
    }
    SDL_DestroySurface(icon);
    return true; 
}

bool game_load_media(struct Game *g){
    g->background = IMG_LoadTexture(g->renderer,"yui.jpeg");
    if(!g->background){
        fprintf(stderr,"Error loading Yui: %s\n",SDL_GetError());
        return false;
    }
    return true;
}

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
    g->is_running=true;
    return true; 
}

void game_free(struct Game **game){
    if(*game){
        struct Game *g = *game;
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
        SDL_Quit();
        free(g);
        g= NULL;
        *game = NULL;
    }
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
                        default: 
                            break;
                    }
                    break;
                default:
                    break;
        }
    }
}

void game_draw(struct Game *g){
   
    SDL_RenderClear(g->renderer);
     SDL_RenderTexture(g->renderer,g->background,NULL,NULL);

    SDL_RenderPresent(g->renderer);
}

void game_run(struct Game *g){
    while(g->is_running){
        game_events(g);
        game_draw(g);
        SDL_Delay(16);
    }
}

int main(int argc,char *argv[]){
    bool exit_status = EXIT_FAILURE; 
   
    struct Game *game = NULL;
   
    if(game_new(&game)){
        game_run(game);
        exit_status = EXIT_SUCCESS;
    }

    game_free(&game);
    return exit_status ;
}