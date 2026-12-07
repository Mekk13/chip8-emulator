#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "SDL.h"
#include <string.h>


typedef struct{
       SDL_Window *window; 
       SDL_Renderer *renderer;
} sdl_t ;

typedef struct{
        int window_width; 
        int window_height; 
        char* window_title;

        
        uint32_t bg_color; // RGBA8888
        uint32_t fg_color; 

} config_t; 

void create_window(SDL_Window **w, config_t *config){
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

bool config_initialize(config_t *config, int argc, char* argv[]){

        config->window_width = 640;
        config->window_height = 320;
        config->window_title = "Chip8 Screen";
        
        config->bg_color = 0x0F0731FF;
        config->fg_color = 0xFFFFFFFF;

        for (int i = 1; i< argc; i++){
                if(strcmp(argv[i],"--width") == 0 && i+1 < argc){
                        int w = atoi(argv[i+1]);  // if it is 0 , it's either an error or "0" which is invalid by design as a width so it works as error handling
                        if (w <= 0){
                                fprintf(stderr, "invalid width value (must be > 0)\n");
                                return false; 
                        }
                        config->window_width = w; 
                        i++;
                } else if (strcmp(argv[i], "--height") == 0 && i+1 < argc) {
                        int h = atoi(argv[i+1]);
                        if (h <= 0){
                                fprintf(stderr, "invalid height value (mult be > 0)\n");
                                return false;
                        }
                        config->window_height = h; 
                        i++;
                } else if (strcmp(argv[i], "--title") == 0 && i+1 < argc){
                       config->window_title = argv[i+1];
                       i++;
                }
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

int main(int argc, char* argv[]){

        fprintf(stdout, "Hello World\n");
        
        config_t config = {0};
        if(!config_initialize(&config, argc, argv)){
                exit(EXIT_FAILURE);
        }


        sdl_t sdl = {0};
        if (!sdl_initialize(&sdl,&config)) return 1;

        clear_screen(&config, sdl.renderer);       

        bool isquit = false;
        SDL_Event event; 
        while (!isquit){
                if (SDL_PollEvent(&event)){
                        if(event.type == SDL_QUIT)
                                isquit = true;
                }
                SDL_RenderPresent(sdl.renderer);
                SDL_Delay(16);
        }

        sdl_cleanup(&sdl);

        return 0;
}


