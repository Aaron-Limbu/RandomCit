#ifndef MAIN_H
#define MAIN_H

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

#define SDL_FLAGS SDL_INIT_VIDEO

#define title "test"
#define wheight 800
#define wwidht 600

#define fontsize 40
#define fColor (SDL_Color){0,0,0,255}
#define TEXT_D "YUI"
#define TEXT_V  3
#define WHITE_COLOR (SDL_Color){255,255,255,255}
#define BUBBLE_RADIUS 15

#ifndef PI
#define PI 3.14159265358979323846
#endif

#define PLAYER_V 5

#endif

//?