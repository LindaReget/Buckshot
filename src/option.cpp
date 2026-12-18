#include "h.h"

constexpr int rescount = 6;
constexpr int resolutions[] = {
    480, 320,
    800, 480,
    1024, 600,
    1280, 720,
    1600, 900,
    1920, 1080
};
constexpr float multipliers[] = {
    1.2,
    2.0,
    2.5,
    3.2,
    4.0,
    5.2
};

// Returns 0 for Quit, 1 for Error, 2 for Back, 3 for Restart
int optionHandler(SDL_Window* win, SDL_Renderer* red){
    int returntype{0};
    int ptsize = 10 * MULTIPLIER;
    TTF_Font* winf;
    if(genFont(winf, "assets/winfont.ttf", ptsize)){ return 1; }

    SDL_Texture* rest = genFontTexture(red, winf, SDL_Color{255, 255, 255, 255}, "Window Resolution");
    if(rest == nullptr){ return 1; }

    SDL_Texture* resb[rescount]{};
    int count{};
    for(int i = 0; i < rescount; ++i){
        resb[i] = genFontTexture(
            red, winf, 
            SDL_Color(255, 255, 255, 255),
            std::to_string(resolutions[i * 2]) + 'x' + std::to_string(resolutions[i * 2 + 1])
        );
        if(resb[i] == nullptr){ return 1; }
    }
    int resbtotal = resb[rescount - 1]->w;
    int resbmode = 0;
    int resbx = WIDTH/2;
    int resby = 0;

    SDL_Texture* fult = genFontTexture(red, winf, SDL_Color{255, 255, 255, 255}, "Fullscreen");
    if(fult == nullptr){ return 1; }

    SDL_Texture* fulb[2]{
        genFontTexture(red, winf, SDL_Color{255, 255, 255, 255}, "False"),
        genFontTexture(red, winf, SDL_Color{255, 255, 255, 255}, "True"),
    };
    if(fulb[0] == nullptr || fulb[1] == nullptr){ return 1; }
    int fulbmode = static_cast<int>(FULLSCREEN);
    int fulbtotal = fulb[0]->w;
    int fulbx = WIDTH/2;
    int fulby = ptsize;

    SDL_Texture* back = genFontTexture(red, winf, SDL_Color{255, 255, 255, 255}, "Back");
    if(back == nullptr){ return 1; }
    int backw = back->w;
    int backh = back->h;
    int backx = 0;
    int backy = HEIGHT - backh;

    SDL_SetRenderDrawColor(red, 35, 35, 35, 255);
    Uint64 starttime{};
    SDL_Event e;
    bool running{true};
    while(running){
        starttime = SDL_GetTicks();
        while(SDL_PollEvent(&e)){
            if(e.type == SDL_EVENT_QUIT){ returntype = 0; running = false; break; }
            else if(e.type == SDL_EVENT_MOUSE_BUTTON_DOWN){
                float mx, my;
                SDL_GetMouseState(&mx, &my);
                if(mx >= resbx && mx <= resbx + resbtotal && my >= resby && my <= resb[0]->h && resbmode == 0){ resbmode = 1; }
                else if(resbmode == 1 && mx >= resbx && mx <= resbx + resbtotal && my >= 0 && my <= ptsize * rescount){
                    int layer = static_cast<int>(my / ptsize);
                    if(layer != 0){ RES = layer <= RES ? layer - 1 : layer; }
                    resbmode = 0;
                    if(!SDL_SetWindowSize(win, resolutions[RES * 2], resolutions[RES * 2 + 1])){
                        SDL_Log("Failed on setting window size: %s\n", SDL_GetError());
                        returntype = 1;
                        running = false;
                        break;
                    }
                    MULTIPLIER = multipliers[RES];
                    WIDTH = resolutions[RES * 2];
                    HEIGHT = resolutions[RES * 2 + 1];
                    returntype = 3; 
                    running = false;
                    break;
                }
                else if(resbmode != 1 && mx >= fulbx && mx <= fulbx + fulbtotal && my >= fulby && my <= fulby + fulb[0]->h){
                    FULLSCREEN = !FULLSCREEN;
                    fulbmode = static_cast<int>(FULLSCREEN);
                    if(!SDL_SetWindowFullscreen(win, FULLSCREEN)){
                        SDL_Log("Failed on fullscreen: %s\n", SDL_GetError());
                        returntype = 1; 
                        running = false;
                        break;
                    }
                    int w, h;
                    if(!SDL_GetWindowSizeInPixels(win, &w, &h)){
                        SDL_Log("Failed on fullscreen check: %s\n", SDL_GetError());
                        returntype = 1; 
                        running = false;
                        break;
                    }
                    if(FULLSCREEN){ MULTIPLIER = (w / static_cast<float>(resolutions[RES * 2])) * multipliers[RES]; }
                    else{ MULTIPLIER = multipliers[RES]; }
                    std::cout << "W: " << w << " res: " << resolutions[RES] << " MUL: " << multipliers[RES] << " M: " << MULTIPLIER << std::endl;
                    WIDTH = w;
                    HEIGHT = h;
                    returntype = 3;
                    running = false;
                    break;
                }
                else if(mx >= backx && mx <= backx + backw && my >= backy && my <= backy + backh){ returntype = 2; running = false; break; }
                else{ resbmode = 0; }
            }
        }
        SDL_RenderClear(red);
        redTexture(red, fult, 0, 0, fult->w, fult->h, 0, ptsize * 1, fult->w, fult->h);
        redTexture(red, rest, 0, 0, rest->w, rest->h, 0, ptsize * 0, rest->w, rest->h);
        if(resbmode == 0 ){
            redTexture(red, resb[RES], 0, 0, resb[RES]->w, resb[RES]->h, resbx, resby, resb[RES]->w, resb[RES]->h);
            redTexture(red, fulb[fulbmode], 0, 0, fulb[fulbmode]->w, fulb[fulbmode]->h, fulbx, fulby, fulb[fulbmode]->w, fulb[fulbmode]->h);
        }
        else if(resbmode == 1){
            redTexture(red, resb[RES], 0, 0, resb[RES]->w, resb[RES]->h, resbx, resby, resb[RES]->w, resb[RES]->h);
            int count{-1};
            for(int i = 0; i < rescount; ++i){
                ++count;
                if(i == RES){ --count; continue; }
                redTexture(red, resb[i], 0, 0, resb[i]->w, resb[i]->h, resbx, ptsize * (1 + count), resb[i]->w, resb[i]->h);
            }
        }
        redTexture(red, back, 0, 0, backw, backh, backx, backy, backw, backh);
        SDL_RenderPresent(red);
        
        Uint64 delaytime = std::min(static_cast<Uint64>(0),(1000 / 60) - (SDL_GetTicks() - starttime));
        SDL_Delay(static_cast<Uint32>(delaytime));
    }

    TTF_CloseFont(winf);
    SDL_DestroyTexture(rest);
    for(int i = 0; i < rescount; ++i){ SDL_DestroyTexture(resb[i]); }
    SDL_DestroyTexture(fult);
    SDL_DestroyTexture(fulb[0]);
    SDL_DestroyTexture(fulb[1]);
    SDL_DestroyTexture(back);
    TTF_CloseFont(winf);
    return returntype;
}