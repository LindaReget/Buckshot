#include "h.h"
#include "state.h"

// Returns 0 for Nothing, 1 for Error, 2 for Quit, 3 for Block, 4 for UnBlock, 5 for Fire, 6 for Up, 7 for Down
int inputHandler(Keys &k){
    int returntype{0};
    SDL_Event e;
    while(SDL_PollEvent(&e)){
        if(e.type == SDL_EVENT_QUIT){ returntype = 2; break; }
        else if(e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat){
            if(e.key.scancode == k.block){ returntype = 3; }
            else if(e.key.scancode == k.fire){ returntype = 5; }
            else if(e.key.scancode == k.up){ returntype = 6; }
            else if(e.key.scancode == k.down){ returntype = 7; }
        }
        else if(e.type == SDL_EVENT_KEY_UP){
            if(e.key.scancode == k.block){ returntype = 4; }
        }
    }

    return returntype;
}