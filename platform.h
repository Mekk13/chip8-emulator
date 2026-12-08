#ifndef PLATFORM_HEADER
#define PLATFORM_HEADER

#include <stdbool.h>
#include "SDL.h"
#include "config.h"

typedef struct{
       SDL_Window *window; 
       SDL_Renderer *renderer;
} sdl_t ;

bool sdl_initialize(sdl_t *sdl, config_t *config);

void sdl_cleanup(sdl_t *sdl);

void clear_screen(config_t *config , SDL_Renderer *renderer);

#endif
