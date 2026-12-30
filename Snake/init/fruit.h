#ifndef FRUIT_H
#define FRUIT_H

#include "game_init.h"

struct Fruit {
	SDL_Color color; 
	SDL_Renderer *renderer;
	SDL_FRect frect;
	float x;
	float y; 
};

bool load_fruit(struct Fruit **fruit, SDL_Renderer *renderer);
void fruit_draw(struct Fruit *fruit);
void fruit_free(struct Fruit **fruit);

#endif

