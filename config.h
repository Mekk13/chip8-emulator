#ifndef CONFIG_HEADER
#define CONFIG_HEADER

#include <stdint.h>
#include <stdbool.h>

typedef struct{
        int window_width; 
        int window_height; 
        char* window_title;
        int scale_factor; // height & width are scaled according to this nr
        
        uint32_t bg_color; // RGBA8888
        uint32_t fg_color; 

} config_t;

bool config_initialize(config_t *config, int argc, char* argv[]);

#endif 
