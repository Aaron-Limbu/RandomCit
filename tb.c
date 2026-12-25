#include "tb.h"

void blit_symmetric_points(SDL_Surface *src_surf,SDL_Surface *target_surf,int radius,int x, int y){
    SDL_BlitSurface(src_surf,NULL,target_surf,&(SDL_Rect){radius+x,radius+ y,src_surf->w,src_surf->h});
    SDL_BlitSurface(src_surf,NULL,target_surf,&(SDL_Rect){radius+x,radius- y,src_surf->w,src_surf->h});
    SDL_BlitSurface(src_surf,NULL,target_surf,&(SDL_Rect){radius-x,radius+ y,src_surf->w,src_surf->h});
    SDL_BlitSurface(src_surf,NULL,target_surf,&(SDL_Rect){radius-x,radius- y,src_surf->w,src_surf->h});
    SDL_BlitSurface(src_surf,NULL,target_surf,&(SDL_Rect){radius+y,radius+ x,src_surf->w,src_surf->h});
    SDL_BlitSurface(src_surf,NULL,target_surf,&(SDL_Rect){radius+y,radius- x,src_surf->w,src_surf->h});
    SDL_BlitSurface(src_surf,NULL,target_surf,&(SDL_Rect){radius-y,radius+ x,src_surf->w,src_surf->h});
    SDL_BlitSurface(src_surf,NULL,target_surf,&(SDL_Rect){radius-y,radius- x,src_surf->w,src_surf->h});


}

SDL_Surface *bubble_create_text(const char *str,float size, int radius,SDL_Color inner_col,SDL_Color outer_col){
    TTF_Font *f = TTF_OpenFont("Plymouth.ttf",size);
    if(!f){
        fprintf(stderr,"failed font: %s\n",SDL_GetError());
        return NULL;
    }
    SDL_Surface *surf = TTF_RenderText_Blended(f,str,0,outer_col);
    if(!surf){
        fprintf(stderr,"error surface: %s\n",SDL_GetError());
        TTF_CloseFont(f);
        return NULL;
    }
    SDL_Surface *target_surf = SDL_CreateSurface(surf->w + radius *2,surf->h + radius*2, SDL_PIXELFORMAT_ABGR32);
    if(!target_surf){
        fprintf(stderr,"error target surface: %s\n",SDL_GetError());
        SDL_DestroySurface(target_surf);
        TTF_CloseFont(f);
        return NULL;
    }
    //bresenham's circle drawing alogrithm 
    int x = 0 ;
    int y = radius ;
    int d = 3 - 2 * radius;
    blit_symmetric_points(surf,target_surf,radius,x,y);
    //calculates arc of circle 1/8th ig
    while(y>=x){
        x++;
        if(d>0){
            y--;
            d = d + 4 * (x-y) + 10;
        }else{
            d = d + 4 * x + 6; 
        }
        blit_symmetric_points(surf,target_surf,radius,x,y);//plots arc by arc ig
    }

    //Polar Coordinates Trigonometry Algorithm
    // for (int i=0;i<(2 * PI * radius);i++){
    //     double rad = (double)i / radius;
    //     int x = (int)(cos(rad) * radius) + radius;
    //     int y = (int)(sin(rad) * radius) + radius;
    //     SDL_BlitSurface(surf,NULL,target_surf,&(SDL_Rect){x,y,surf->w,surf->h});

    // }
    SDL_DestroySurface(surf);
    surf = NULL;
    surf = TTF_RenderText_Blended(f,str,0,inner_col);
    TTF_CloseFont(f);
    f=NULL;
    if(!surf){
        fprintf(stderr,"error surface: %s\n",SDL_GetError());
        SDL_DestroySurface(target_surf);    
        return NULL;
    }
    SDL_BlitSurface(surf,NULL,target_surf,&(SDL_Rect){radius,radius,surf->w,surf->h});

    SDL_DestroySurface(surf);
    return target_surf;
    // t->bg_rect.w = (float)surf->w;
    // t->bg_rect.h = (float)surf->h;
}