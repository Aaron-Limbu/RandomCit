#include "p.h"
#include "tb.h"

bool player_new(struct Player **player,SDL_Renderer *render){
    *player = calloc(1,sizeof(struct Player));
    if(*player == NULL){
        fprintf(stderr,"Error allocating mem for player");
        return false;
    }
    struct Player *p = *player;
    p->renderer = render;
    SDL_Surface *surf = IMG_Load("iwin.jpeg");
    if(!surf){
        fprintf(stderr,"Error loading Surface: %s\n",SDL_GetError());
        return false;
    }
    SDL_Surface *bubble_surf = bubble_surface(surf,BUBBLE_RADIUS,WHITE_COLOR);
    SDL_DestroySurface(surf);
    surf = NULL; 
    if(!bubble_surf){
        return false;
    }
    p->image = SDL_CreateTextureFromSurface(p->renderer,bubble_surf);
    SDL_DestroySurface(bubble_surf);
    bubble_surf = NULL;
    if(!p->image){
        fprintf(stderr,"Error loading Player Image: %s\n",SDL_GetError());
        return false;
    }
    //  p->image = IMG_LoadTexture(p->renderer,"iwin.jpeg");
    // if(!p->image){
    //     fprintf(stderr,"Error loading Player Image: %s\n",SDL_GetError());
    //     return false;
    // }
    //     t->textImage = SDL_CreateTextureFromSurface(t->trender,surf);
    // SDL_DestroySurface(surf);
    // surf = NULL;
    
    // if(!t->textImage){
    //     fprintf(stderr,"Error Texture From Surface: %s\n",SDL_GetError());
    //     return false;
    // }
    if(!SDL_GetTextureSize(p->image,&p->rect.w,&p->rect.h)){
        fprintf(stderr,"Error getting texture size: %s\n",SDL_GetError());
        return false; 
    }
    p->keystate = SDL_GetKeyboardState(NULL);
    return true; 
}
void player_draw(const struct Player *p){
    SDL_RenderTexture(p->renderer,p->image,NULL,&p->rect);
}
void player_update(struct Player *p){
    if(p->keystate[SDL_SCANCODE_LEFT] || p->keystate[SDL_SCANCODE_A]){
        p->rect.x -= PLAYER_V;
    }if(p->keystate[SDL_SCANCODE_RIGHT] || p->keystate[SDL_SCANCODE_D]){
        p->rect.x += PLAYER_V;
    }if(p->keystate[SDL_SCANCODE_UP] || p->keystate[SDL_SCANCODE_W]){
        p->rect.y -= PLAYER_V;
    }if(p->keystate[SDL_SCANCODE_DOWN] || p->keystate[SDL_SCANCODE_S]){
        p->rect.y += PLAYER_V;
    }
    
    

}
void player_free(struct Player **player){
    if(*player){
        struct Player *p = *player;
        if(p->image){
            SDL_DestroyTexture(p->image);
            p->image = NULL;
        }
        
        free(p);
        p=NULL;
        *player = NULL;
        printf("Freed Player\n");
    }
}

