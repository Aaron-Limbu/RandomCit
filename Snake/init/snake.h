#ifndef SNAKE_H
#define SNAKE_H

#include "game_init.h"


struct Snake {
	SDL_FRect frect;
	SDL_Renderer *renderer;
	SDL_Event event ; 
	float slength;
	float x;
	float y;
	float width;
	SDL_Color color;
	float dx;
	float dy;
	const bool * keystate; 
};

#define MAX_LENGTH 20

bool load_snake(struct Snake **snake,SDL_Renderer *renderer);
bool snake_new(struct Snake **snake);
void snake_run(struct Snake *snake);
void snake_draw(struct Snake *snake);
void snake_events(struct Snake *snake);
void snake_update(struct Snake *snake,Uint64 last_time, Uint64 current_time);
void snake_free(struct Snake **snake);

#endif 
