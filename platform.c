#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "SDL.h"
#include <string.h>
#include "platform.h"

static void create_window(SDL_Window **w, config_t *config){
        *w = SDL_CreateWindow(config->window_title,SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED, config->window_width, config->window_height, 0);
}

// initialize sdl 
bool sdl_initialize(sdl_t *sdl, config_t *config){
        if(SDL_Init(SDL_INIT_TIMER | SDL_INIT_AUDIO | SDL_INIT_VIDEO)){
                fprintf(stderr, "Error initializing SDL: %s\n", SDL_GetError());
                return false;
        }
        
        create_window(&sdl->window, config);
        if(!sdl->window){
                fprintf(stderr,"Error initializing sdl window %s\n", SDL_GetError());
                return false; 
        }

        
        sdl->renderer = SDL_CreateRenderer(sdl->window, -1, SDL_RENDERER_ACCELERATED);
        if(!sdl->renderer){
                fprintf(stderr,"Error initializing renderer\n");
                return false;
        }

        return true;
}

void sdl_cleanup(sdl_t *sdl){
        SDL_DestroyRenderer(sdl->renderer);
        SDL_DestroyWindow(sdl->window);
        SDL_Quit();
}

void clear_screen(config_t *config,SDL_Renderer *renderer){
        
        const uint8_t r = config->bg_color >> 24; 
        const uint8_t g = ( config->bg_color >> 16 ) & 0xFF; 
        const uint8_t b = ( config->bg_color >> 8 ) & 0xFF; 

        SDL_SetRenderDrawColor(renderer, r , g , b , SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);
}


