#include "game_init.h"


bool app_init(struct Application *app){
    if(!SDL_Init(SDL_FLAGS)){
        fprintf(stderr,"Failed to start: %s\n",SDL_GetError());
        return false;
    }
    app->window = SDL_CreateWindow(APP_TITLE,WINDOW_WIDTH,WINDOW_HEIGHT,0);
    if(!app->window){
        fprintf(stderr,"Failed to start: %s\n",SDL_GetError());
        return false;
    }
    app->renderer = SDL_CreateRenderer(app->window,NULL);
    if(!app->renderer){
        fprintf(stderr,"Failed to start: %s\n",SDL_GetError());
        return false;
    }
    return true;
}

bool app_new(struct Application **app){
    *app = calloc(1,sizeof(struct Application));
    if(*app == NULL){
        fprintf(stderr,"Error");
        return false;
    }
    struct Application *a = *app;
    if(!app_init(a)){
        return false;
    }
	if(!load_snake(&a->snake , a->renderer)){
		return false; 
	}if(!load_fruit(&a->fruit,a->renderer)){
		return false;
	}
    a->is_running = true;
    return true;
}

void app_draw(struct Application *app){
    SDL_SetRenderDrawColor(app->renderer,0,0,0,255);
	SDL_RenderClear(app->renderer);
	SDL_RenderTexture(app->renderer,app->texture,NULL,NULL);
	snake_draw(app->snake);
	fruit_draw(app->fruit);
	SDL_RenderPresent(app->renderer);

}

void app_events(struct Application *app){
    while(SDL_PollEvent(&app->event)){
        switch(app->event.type){
            case SDL_EVENT_QUIT:
				app->is_running = false;
				break;
			case SDL_EVENT_KEY_DOWN:
				switch(app->event.key.scancode){
					case SDL_SCANCODE_ESCAPE:
						app->is_running = false;
						break;
					default: 
						break;
				}
				
            default: 
                break;
        }
    }
}

void app_run(struct Application *app){
    Uint64 last_time = SDL_GetTicks();
	Uint64 current_time = last_time + 1000;

	while(app->is_running){
		app_events(app);
		snake_update(app->snake,last_time, current_time);
		app_draw(app);
		SDL_Delay(16);
    }
}


void app_free(struct Application **app){
    if(*app){
        struct Application *a = *app;
		if(a->fruit){
			fruit_free(&a->fruit);
		}
		if(a->snake){
			snake_free(&a->snake);
		}
        if(a->texture){
			SDL_DestroyTexture(a->texture);
			a->texture = NULL;
		}
		if(a->renderer){
            SDL_DestroyRenderer(a->renderer);
            a->renderer = NULL;
        }
        if(a->window){
            SDL_DestroyWindow(a->window);
            a->window = NULL;
        }
        printf("[+] Exited \n");
        SDL_Quit();
        free(a);
        a = NULL;
        *app = NULL;
    }
}
