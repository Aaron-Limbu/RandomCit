#include "snake.h"
#include <stdio.h>


bool load_snake(struct Snake **snake,SDL_Renderer *renderer){
	*snake = calloc(1,sizeof(struct Snake));
	if(*snake == NULL){
		fprintf(stderr,"Failed to allocate memory");
		return false; 
	}
	struct Snake *s = *snake; 
	s->renderer = renderer ;
	s->x = 0;
	s->y = 0;
	s->width = 30;
	float height = 20;
	s->color = (SDL_Color){0,255,0,255};	 
	s->frect = (SDL_FRect){s->x,s->y,s->width,height }; 
	s->keystate = SDL_GetKeyboardState(NULL);
	return true; 
}

void snake_update(struct Snake *snake,Uint64 last_time, Uint64 current_time){
	float vel = 1.25;
	float dt = (float)(current_time - last_time) / 1000;
	if(snake->keystate[SDL_SCANCODE_A]){
		snake->dx = -1;
		snake->dy = 0;
	}
	if(snake->keystate[SDL_SCANCODE_D]){
		snake->dx = 1;
		snake->dy = 0;
	}
	if(snake->keystate[SDL_SCANCODE_W]){
		snake->dx = 0;
		snake->dy = -1; 
	}
	if(snake->keystate[SDL_SCANCODE_S]){
		snake->dx = 0;
		snake->dy = 1; 
	}
	snake->frect.x += snake->dx * vel * dt; 
	snake->frect.y += snake->dy * vel * dt; 		
}

void snake_events(struct Snake *snake){
}


void snake_draw(struct Snake *s){
	SDL_SetRenderDrawColor(s->renderer,s->color.r,s->color.g,s->color.b,s->color.a);
	SDL_RenderFillRect(s->renderer,&s->frect);
}


void snake_free(struct Snake **snake){
	if(*snake){
		struct Snake *s = *snake;
		
		if(s->renderer){
			SDL_DestroyRenderer(s->renderer);
			s->renderer = NULL; 
		}
		free(s);
		s = NULL;
		*snake = NULL;
			
	}
}
