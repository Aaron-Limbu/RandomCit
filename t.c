#include "t.h"
#include "tb.h"

bool text_new(struct Text **ftext,SDL_Renderer *trender){
    *ftext = calloc(1,sizeof(struct Text));
    if(*ftext == NULL){
        fprintf(stderr,"Error allocating mem for text");
        return false;
    }
    struct Text *t = *ftext;
    t->trender = trender;
    // TTF_Font *f = TTF_OpenFont("Plymouth.ttf",fontsize);
    // if(!f){
    //     fprintf(stderr,"failed font: %s\n",SDL_GetError());
    //     return false;
    // }
    // SDL_Surface *surf = TTF_RenderText_Blended(f,TEXT_D,0,fColor);
    // TTF_CloseFont(f);
    // f=NULL;
    // if(!surf){
    //     fprintf(stderr,"error surface: %s\n",SDL_GetError());
        
    //     return false;
    // }
    SDL_Surface *surf = bubble_create_text(TEXT_D,fontsize,BUBBLE_RADIUS,WHITE_COLOR,fColor);
    if(!surf){
        fprintf(stderr,"Error loading bubble create text");
        return false; 
    }
    t->bg_rect.w = (float)surf->w;
    t->bg_rect.h = (float)surf->h;
    t->textImage = SDL_CreateTextureFromSurface(t->trender,surf);
    SDL_DestroySurface(surf);
    surf = NULL;
    t->x_vel = TEXT_V;
    t->y_vel = TEXT_V;

    if(!t->textImage){
        fprintf(stderr,"Error Texture From Surface: %s\n",SDL_GetError());
        return false;
    }
    // if(!SDL_SetTextureScaleMode(t->textImage,SDL_SCALEMODE_NEAREST)){
    //     fprintf(stderr,"Error setting scale mode: %s\n",SDL_GetError());
    //     return false;
    // }
    
    
    return true;
}
void text_draw(const struct Text *t){
    SDL_RenderTexture(t->trender,t->textImage,NULL,&t->bg_rect);
}

void text_update(struct Text *t){
    t->bg_rect.x += t->x_vel;
    t->bg_rect.y += t->y_vel;
    if(t->bg_rect.x + t->bg_rect.w > wwidht){
        // t->bg_rect.x = wwidht - t->bg_rect.w;
        t->x_vel = -TEXT_V;
    } else if (t->bg_rect.x <0){
        t->x_vel = TEXT_V;
    }
    if (t->bg_rect.y + t->bg_rect.h > wheight){
        t->y_vel = -TEXT_V;
    }else if (t->bg_rect.y < 0 ){
        t->y_vel = TEXT_V;
    }
}

void text_free(struct Text **ftext){
    if(*ftext){
        struct Text *t = *ftext;
        if(t->textImage){
            SDL_DestroyTexture(t->textImage);
            t->textImage = NULL;
        }
        
        free(t);
        t=NULL;
        *ftext = NULL;
        printf("Freed text local and on struct Game");
    }
}