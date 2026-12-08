#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "config.h"

#define WIDTH 64
#define HEIGHT 32

bool config_initialize(config_t *config, int argc, char* argv[]){
        
        config->scale_factor = 20;
        config->window_width = 64;
        config->window_height = 32;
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
                                fprintf(stderr, "invalid height value (must be > 0)\n");
                                return false;
                        }
                        config->window_height = h; 
                        i++;
                } else if (strcmp(argv[i], "--title") == 0 && i+1 < argc){
                       config->window_title = argv[i+1];
                       i++;
                } else if (strcmp(argv[i], "--scale") == 0 && i+1 < argc){
                        int s = atoi(argv[i+1]);
                        if (s <=0 ){
                                fprintf(stderr, "invalid scale value (must be > 0)\n");
                                return false;
                        }
                        config->scale_factor = s; 
                        i++;

                }
        }
        config->window_height *= config->scale_factor;
        config->window_width *= config->scale_factor;
        return true;

}

