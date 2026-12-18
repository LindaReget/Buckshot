#include "h.h"
#include "state.h"

int connectFail(SDL_Renderer* red, TTF_Font* font, const std::string& msg){
    SDL_Texture* load = genFontTexture(red, font, SDL_Color{255, 255, 255, 255}, msg);
    if(load == nullptr){ return 1; }
    int loadw = load->w;
    int loadh = load->h;
    int loadx = (WIDTH - loadw)/2;
    int loady = (HEIGHT - loadh)/2;
    
    SDL_Texture* back = genFontTexture(red, font, SDL_Color{255, 255, 255, 255}, "Back");
    if(back == nullptr){ return 1; }
    int backw = back->w;
    int backh = back->h;
    int backx = 0;
    int backy = HEIGHT - backh;

    SDL_SetRenderDrawColor(red, 0, 0, 0, 255);
    SDL_Event e;
    int running{true};
    int returntype{0};
    while(running){
        while(SDL_PollEvent(&e)){
            if(e.type == SDL_EVENT_QUIT){
                returntype = 0; 
                running = false;
                break;
            }
            else if(e.type == SDL_EVENT_MOUSE_BUTTON_DOWN){
                float mx, my;
                SDL_GetMouseState(&mx, &my);
                if(mx >= backx && mx <= backx + backw && my >= backy && my <= backy + backh){
                    returntype = 2;
                    running = false;
                    break;
                }
            }
        }
        SDL_RenderClear(red);
        redTexture(red, load, 0, 0, loadw, loadh, loadx, loady, loadw, loadh);
        redTexture(red, back, 0, 0, backw, backh, backx, backy, backw, backh);
        SDL_RenderPresent(red);
        SDL_Delay(100);
    }
    
    SDL_DestroyTexture(load);
    SDL_DestroyTexture(back);
    return returntype;
}

// Returns 0 for Quit, 1 for Error, 2 for Back, 3 for Ok
int loadGame(SDL_Renderer* red, Socket &sock, Player& p, Game &g){
    int returntype{0};
    int ptsize = 10 * MULTIPLIER;
    TTF_Font* font;
    if(genFont(font, "assets/winfont.ttf", ptsize)){ return 1; }

    SDL_Texture* load = genFontTexture(red, font, SDL_Color{255, 255, 255, 255}, "Loading Game");
    if(load == nullptr){ return 1; }
    int loadw = load->w;
    int loadh = load->h;
    int loadx = (WIDTH - loadw)/2;
    int loady = (HEIGHT - loadh)/2;

    SDL_Texture* back = genFontTexture(red, font, SDL_Color{255, 255, 255, 255}, "Back");
    if(back == nullptr){ return 1; }
    int backw = back->w;
    int backh = back->h;
    int backx = 0;
    int backy = HEIGHT - backh;

    sock.sendStr("/INFO");
    SDL_SetRenderDrawColor(red, 0, 0, 0, 255);
    SDL_Event e;
    int count{};
    while(true){
        ++count;
        sock.poll();
        std::string set = sock.consume();
        if(set.size()){
            nlohmann::json data = nlohmann::json::parse(set);
            if(INFOHandler(p, g, data)){ SDL_Log("Error in INFOHanlder\n"); returntype = 1; break; }
            SDL_Time stamp;
            if(!SDL_GetCurrentTime(&stamp)){ SDL_Log("Error in SDL_GetCurrentTime(): %s", SDL_GetError()); returntype = 1; break; }
            p.timeoffset = SDL_GetTicks() - (stamp / 1000000);
            g.target = 0;
            returntype = 3;
            break;
        }
        else if(count > 50){ returntype = connectFail(red, font, "Failed to ping server"); break; }
        
        while(SDL_PollEvent(&e)){ if(e.type == SDL_EVENT_QUIT){ break; } }
        SDL_RenderClear(red);
        redTexture(red, load, 0, 0, loadw, loadh, loadx, loady, loadw, loadh);
        redTexture(red, back, 0, 0, backw, backh, backx, backy, backw, backh);
        SDL_RenderPresent(red);
        SDL_Delay(100);
    }
    TTF_CloseFont(font);
    SDL_DestroyTexture(load);
    SDL_DestroyTexture(back);
    return returntype;
}

// Returns 0 for Ok, 1 for Error
int loadAssets(SDL_Renderer* red, Assets &a){
    std::string base = SDL_GetBasePath();
    SDL_Texture* shogun = genTexture(red, base + "assets/shogun.png");
    // SDL_Texture* shogun = genTexture(red, base + "assets/shogun.png");
    // SDL_Texture* shogun = genTexture(red, base + "assets/shogun.png");
    // SDL_Texture* shogun = genTexture(red, base + "assets/shogun.png");
    // SDL_Texture* shogun = genTexture(red, base + "assets/shogun.png");
    if(shogun == nullptr){ return 1; }
    SDL_Texture* bullet = genTexture(red, base + "assets/bullet.png");
    SDL_Texture* tracer = genTexture(red, base + "assets/tracer.png");
    if(bullet == nullptr || tracer == nullptr){ return 1; }

    a.models[0] = shogun;
    a.bullet = bullet;
    a.tracer = tracer;
    return 0;
}

// Returns 0 for Ok, 1 for Error
int loadKeys(SDL_Renderer* red, Keys &k){
    k.block = SDL_SCANCODE_SPACE;
    k.fire = SDL_SCANCODE_D;
    k.up = SDL_SCANCODE_W;
    k.down = SDL_SCANCODE_S;
    return 0;
}