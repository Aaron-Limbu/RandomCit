#include "fruit.h"

bool load_fruit(struct Fruit **fruit,SDL_Renderer *renderer){
	*fruit = calloc(1,sizeof(struct Fruit));
	if(*fruit == NULL){
		fprintf(stderr,"failed to allocate fruit memory");
		return false;
	}
	struct Fruit *f = *fruit ;
	f->renderer = renderer;
	f->color = (SDL_Color){255,0,0,255};
	f->frect = (SDL_FRect){f->x,f->y,10,10};

	return true;
}

void fruit_draw(struct Fruit *f){
	SDL_SetRenderDrawColor(f->renderer,f->color.r,f->color.g,f->color.b,f->color.a);
	SDL_RenderFillRect(f->renderer,&f->frect);
}

void fruit_free(struct Fruit **fruit){
	if(*fruit){
		struct Fruit *f = *fruit;
		if(f->renderer){
			SDL_DestroyRenderer(f->renderer);
			f->renderer = NULL;
		}
		free(f);
		f = NULL;
		*fruit = NULL;
	}
}
