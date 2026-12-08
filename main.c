#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "SDL.h"
#include "chip8.h"
#include "platform.h"
#include "config.h"

int main(int argc, char* argv[]){

        fprintf(stdout, "Hello World\n");
        
        config_t config = {0};
        if(!config_initialize(&config, argc, argv)){
                return EXIT_FAILURE;
        }


        sdl_t sdl = {0};
        if (!sdl_initialize(&sdl,&config)) return EXIT_FAILURE;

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


