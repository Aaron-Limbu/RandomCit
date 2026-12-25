#ifndef TEXT_H
#define TEXT_H

#include "a.h"



struct Text {
    SDL_Renderer *trender;
    SDL_FRect bg_rect;
    float x_vel;
    float y_vel;
    SDL_Texture *textImage;
};

bool text_new(struct Text **ftext,SDL_Renderer *trender);
void text_draw(const struct Text *t);
void text_update(struct Text *t);
void text_free(struct Text **ftext);


#endif