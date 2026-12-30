#ifndef GAME_INIT
#define GAME_INIT


#include "../main.h"
#include "snake.h"
#include "fruit.h"

struct Application { 
    SDL_Renderer *renderer;
    SDL_Window *window;
    SDL_Texture *texture;
    SDL_Event event;
	bool is_running ;
	struct Snake *snake;
	struct Fruit *fruit;
};

bool app_init(struct Application *app);
bool app_new(struct Application **app);
void app_run(struct Application *app);
void app_free(struct Application **app);

#endif
