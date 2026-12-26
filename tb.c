#include "tb.h"

SDL_Surface *solid_color_surface(SDL_Surface *src_surf, SDL_Color color);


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

SDL_Surface *solid_color_surface(SDL_Surface *src_surf, SDL_Color color){
    if (!src_surf) {
        fprintf(stderr, "Error surface is NULL\n");
        return NULL;
    }

    SDL_Surface *color_surf = SDL_ConvertSurface(src_surf, SDL_PIXELFORMAT_RGBA32);
    if (!color_surf) {
        fprintf(stderr, "Error converting surface: %s\n", SDL_GetError());
        return NULL;
    }

    bool must_lock = SDL_MUSTLOCK(color_surf);
    if (must_lock && !SDL_LockSurface(color_surf)) {
        fprintf(stderr, "Error locking surface: %s\n", SDL_GetError());
        SDL_DestroySurface(color_surf);
        return NULL;
    }

    const SDL_PixelFormatDetails *format_details = SDL_GetPixelFormatDetails(color_surf->format);
    Uint8 *base = (Uint8 *)color_surf->pixels;

    for (int y = 0; y < color_surf->h; y++) {
        Uint32 *row = (Uint32 *)(base + y * color_surf->pitch);
        for (int x = 0; x < color_surf->w; x++) {
            Uint8 r, g, b, a;
            SDL_GetRGBA(row[x], format_details, NULL, &r, &g, &b, &a);
            if (a > 0) {
                row[x] = SDL_MapRGBA(format_details, NULL, color.r, color.g, color.b, a);
            }
        }
    }

    if (must_lock) {
        SDL_UnlockSurface(color_surf);
    }
    return color_surf;

}

SDL_Surface *bubble_surface(SDL_Surface *src_surf,int radius, SDL_Color outer_col){
    if(!src_surf){
        fprintf(stderr,"Error surface is NULL\n");
        return NULL;
    }
    int width = src_surf->w + radius*2;
    int height = src_surf->h +radius*2;
    SDL_Surface *target_surf = SDL_CreateSurface(width,height, src_surf->format);

    if(!target_surf){
        fprintf(stderr,"error creating new surf: %s\n",SDL_GetError());
        return NULL;
    }

    SDL_Surface *outer_surf = solid_color_surface(src_surf,outer_col);
     if(!outer_surf){
        fprintf(stderr,"error creating outer surf %s\n",SDL_GetError());
        SDL_DestroySurface(target_surf);
        return NULL;
    }
    
    int x = 0 ;
    int y = radius ;
    int d = 3 - 2 * radius;
    blit_symmetric_points(outer_surf,target_surf,radius,x,y);
    //calculates arc of circle 1/8th ig
    while(y>=x){
        x++;
        if(d>0){
            y--;
            d = d + 4 * (x-y) + 10;
        }else{
            d = d + 4 * x + 6; 
        }
        blit_symmetric_points(outer_surf,target_surf,radius,x,y);//plots arc by arc ig
    }
    SDL_BlitSurface(outer_surf,NULL,target_surf,&(SDL_Rect){radius,radius,width,height});

    SDL_DestroySurface(outer_surf);
    return target_surf;

}

SDL_Surface *bubble_create_text(const char *str,float size, int radius,SDL_Color inner_col,SDL_Color outer_col){
    TTF_Font *f = TTF_OpenFont("Plymouth.ttf",size);
    if(!f){
        fprintf(stderr,"failed font: %s\n",SDL_GetError());
        return NULL;
    }
    SDL_Surface *text_surf = TTF_RenderText_Blended(f,str,0,outer_col);
    TTF_CloseFont(f);
    f = NULL;

    if(!text_surf){
        fprintf(stderr,"error surface: %s\n",SDL_GetError());
        return NULL;
    }

    SDL_Surface *bubble_surf = bubble_surface(text_surf, radius,outer_col);
    SDL_DestroySurface(text_surf);
    text_surf= NULL;

    if(!bubble_surf){
        return NULL;
    }
    return bubble_surf;
    // SDL_Surface *target_surf = SDL_CreateSurface(surf->w + radius *2,surf->h + radius*2, SDL_PIXELFORMAT_ABGR32);
    // if(!target_surf){
    //     fprintf(stderr,"error target surface: %s\n",SDL_GetError());
    //     SDL_DestroySurface(target_surf);
    //     TTF_CloseFont(f);
    //     return NULL;
    // }
    // //bresenham's circle drawing alogrithm 
    // int x = 0 ;
    // int y = radius ;
    // int d = 3 - 2 * radius;
    // blit_symmetric_points(surf,target_surf,radius,x,y);
    // //calculates arc of circle 1/8th ig
    // while(y>=x){
    //     x++;
    //     if(d>0){
    //         y--;
    //         d = d + 4 * (x-y) + 10;
    //     }else{
    //         d = d + 4 * x + 6; 
    //     }
    //     blit_symmetric_points(surf,target_surf,radius,x,y);//plots arc by arc ig
    // }

    // //Polar Coordinates Trigonometry Algorithm
    // // for (int i=0;i<(2 * PI * radius);i++){
    // //     double rad = (double)i / radius;
    // //     int x = (int)(cos(rad) * radius) + radius;
    // //     int y = (int)(sin(rad) * radius) + radius;
    // //     SDL_BlitSurface(surf,NULL,target_surf,&(SDL_Rect){x,y,surf->w,surf->h});

    // // }
    // SDL_DestroySurface(surf);
    // surf = NULL;
    // surf = TTF_RenderText_Blended(f,str,0,inner_col);
    // TTF_CloseFont(f);
    // f=NULL;
    // if(!surf){
    //     fprintf(stderr,"error surface: %s\n",SDL_GetError());
    //     SDL_DestroySurface(target_surf);    
    //     return NULL;
    // }
    // SDL_BlitSurface(surf,NULL,target_surf,&(SDL_Rect){radius,radius,surf->w,surf->h});

    // SDL_DestroySurface(surf);
    // t->bg_rect.w = (float)surf->w;
    // t->bg_rect.h = (float)surf->h;
}