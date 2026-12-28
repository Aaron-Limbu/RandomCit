#include "player.h"

bool load_player(struct Player **player, SDL_Renderer *renderer){
    *player = calloc(1,sizeof(struct Player));
    if(*player == NULL){
        return false; 
    }
    struct Player *p = *player; 
    p->player_renderer = renderer; 
	p->texture = IMG_LoadTexture(p->player_renderer,"PImage/player.png");
	if(!p->texture){
		fprintf(stderr,"Error loading player image: %s\n",SDL_GetError());
		return false; 
	}

	if(!SDL_GetTextureSize(p->texture,&p->player_rect.w,&p->player_rect.h)){
		fprintf(stderr,"Error getting player texture size: %s",SDL_GetError());
		return false; 
	}
	p->keystate = SDL_GetKeyboardState(NULL);
	
    return true;
}



SDL_FRect player_frame(struct Player *player){
	//confusingly wrote this declarations but SDL_FRect takes x,y,w,h
	//here x is w, y is h, a is x, b is y lols  
	float x = (float)player->player_rect.w / 4;
	float y = (float)player->player_rect.h / 4;
	float a = x * player->anim_row;
	float b = y * player->anim_col;
	SDL_FRect src_rect = {a,b,x,y};
	return src_rect;
}

//100 and 200 are offset (i made it up :P)
bool checkOutofBound(struct Player *player){
	bool out = false;
	if(player->player_rect.x > (WINDOW_WIDTH + player->player_rect.x - 100)- player->player_rect.x){
		player->player_rect.x = (WINDOW_WIDTH + player->player_rect.x - 100)- player->player_rect.x;
		out = true;	
	}else if(player->player_rect.x < -10){
		player->player_rect.x = -10;
		out = true;
	}if(player->player_rect.y > (WINDOW_HEIGHT +player->player_rect.y - 200 ) - player->player_rect.y){
		player->player_rect.y = (WINDOW_HEIGHT +player->player_rect.y - 200) - player->player_rect.y;
		out = true;	
	}else if (player->player_rect.y < 0 ){
		player->player_rect.y = 0;
		out = true;
	}
	
	return out;
}



void player_texture_update(struct Player *player){
	float vel = 5;
	bool moving = false;  
	//try the controls by uncommenting :) but sprite is good that way
	if(player->keystate[SDL_SCANCODE_A]){
		player->player_rect.x -= vel;
		// player->player_rect.y -= vel;
		player->anim_col = 1;
		moving = true; 	
	}if(player->keystate[SDL_SCANCODE_D]){
		player->player_rect.x += vel;
		// player->player_rect.y += vel;
		player->anim_col = 0;
		moving = true; 
	}if(player->keystate[SDL_SCANCODE_W]){
		player->player_rect.y -= vel;
		// player->player_rect.x += vel;
		player->anim_col = 2;
		moving = true; 
	}if(player->keystate[SDL_SCANCODE_S]){
		player->player_rect.y += vel;
		// player->player_rect.x -= vel;
		player->anim_col = 3;
		moving = true ;	
	}
	if(moving){
		player->anim_timer++;
		if(player->anim_timer >= 8){
			player->anim_row = (player->anim_row + 1 ) % 4; 
			player->anim_timer = 0; 
		}
	}else{
		player->anim_row = 0; 
	}
	checkOutofBound(player);
}

void player_draw(struct Player *player){
	SDL_FRect src_rect = player_frame(player);
	SDL_RenderTexture(player->player_renderer,player->texture,&src_rect,
		&(SDL_FRect){player->player_rect.x,player->player_rect.y,128,128});
}



void player_free(struct Player **player){
	if(*player){
		struct Player *p = *player ;
		if(p->player_renderer){
			SDL_DestroyRenderer(p->player_renderer);
			p->player_renderer = NULL;
		}
		free(p);
		p = NULL;
		*player = NULL;
	}
	
}
