#include "h.h"

// Returns: 0 for Quit, 1 for Error, 2 for Options, 3 for More, 4 for Play
int titleHandler(SDL_Window* win, SDL_Renderer* red){
    int returntype{0};
    const char* basedir = SDL_GetBasePath();
    int btngap = 20 * MULTIPLIER;

    SDL_Texture* title = genTexture(red, basedir + std::string("assets/buckshot.png"));
    if(title == nullptr){ return 1; }
    int titlew = static_cast<int>(title->w * 1.5 * MULTIPLIER);
    int titleh = static_cast<int>(title->h * 1.5 * MULTIPLIER);
    int titlex = (WIDTH - titlew)/2;
    int titley = HEIGHT/4 - titleh/2;

    SDL_Texture* beta = genTexture(red, basedir + std::string("assets/beta.png"));
    if(beta == nullptr){ return 1; }
    int betaw = static_cast<int>(beta->w * MULTIPLIER);
    int betah = static_cast<int>(beta->h * MULTIPLIER);
    int betax = 0;
    int betay = HEIGHT - betah;

    SDL_Texture* ver = genTexture(red, basedir + std::string("assets/version.png"));
    if(ver == nullptr){ return 1; }
    int verw = static_cast<int>(ver->w * MULTIPLIER);
    int verh = static_cast<int>(ver->h * MULTIPLIER);
    int verx = WIDTH - verw;
    int very = HEIGHT - verh;

    SDL_Texture* playb = genTexture(red, basedir + std::string("assets/playbtn.png"));
    if(playb == nullptr){ return 1; }
    const int playbfw = 64;
    int playbf = 0;
    int playbw = static_cast<int>(playbfw * MULTIPLIER);
    int playbh = static_cast<int>(playb->h * MULTIPLIER);
    int playbx = (WIDTH - playbw)/2;
    int playby = HEIGHT/2;

    SDL_Texture* optb = genTexture(red, basedir + std::string("assets/optionbtn.png"));
    if(optb == nullptr){ return 1; }
    const int optbfw = 120;
    int optbf = 0;
    int optbw = static_cast<int>(optbfw * MULTIPLIER);
    int optbh = static_cast<int>(optb->h * MULTIPLIER);
    int optbx = (WIDTH + playbw)/2 + btngap;
    int optby = HEIGHT/2;

    SDL_Texture* moreb = genTexture(red, basedir + std::string("assets/morebtn.png"));
    if(moreb == nullptr){ return 1; }
    const int morebfw = 78;
    int morebf = 0;
    int morebw = static_cast<int>(morebfw * MULTIPLIER);
    int morebh = static_cast<int>(moreb->h * MULTIPLIER);
    int morebx = (WIDTH - playbw)/2 - morebw - btngap;
    int moreby = HEIGHT/2;

    SDL_Texture* exitb = genTexture(red, basedir + std::string("assets/exitbtn.png"));
    if(exitb == nullptr){ return 1; }
    const int exitbfw = 66;
    int exitbf = 0;
    int exitbw = static_cast<int>(exitbfw * MULTIPLIER);
    int exitbh = static_cast<int>(exitb->h * MULTIPLIER);
    int exitbx = (WIDTH - exitbw)/2;
    int exitby = HEIGHT/2 + playbh + btngap;

    SDL_Event e;
    Uint64 starttime{};
    bool running{true};
    SDL_SetRenderDrawColor(red, 35, 35, 35, 255);
    while(running){
        starttime = SDL_GetTicks();
        while(SDL_PollEvent(&e)){
            if(e.type == SDL_EVENT_QUIT){ returntype = 0; running = false; break; }
            else if(e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT){
                float mx;
                float my;
                SDL_GetMouseState(&mx, &my);
                if(mx >= playbx && mx <= playbx + playbw && my >= playby && my <= playby + playbh){ playbf = 1; }
                else if(mx >= optbx && mx <= optbx + optbw && my >= optby && my <= optby + optbh){ optbf = 1; }
                // else if(mx >= morebx && mx <= morebx + morebw && my >= moreby && my <= moreby + morebh){ morebf = 1; }
                else if(mx >= exitbx && mx <= exitbx + exitbw && my >= exitby && my <= exitby + exitbh){ exitbf = 1; }
            }
            else if(e.type == SDL_EVENT_MOUSE_BUTTON_UP && e.button.button == SDL_BUTTON_LEFT){
                float mx;
                float my;
                SDL_GetMouseState(&mx, &my);
                if(playbf != 0){
                    playbf = 0;
                    returntype = 4;
                    running = false;
                    break;
                }
                else if(optbf != 0){
                    optbf = 0;
                    returntype = 2;
                    running = false;
                    break;
                }
                else if(morebf != 0){
                    morebf = 0;
                    returntype = 3;
                    running = false;
                    break;
                }
                else if(exitbf != 0){
                    exitbf = 0;
                    returntype = 0;
                    running = false;
                    break;
                }
            }
        }
        SDL_RenderClear(red);
        redTexture(red, title, 0, 0, titlew, titleh, titlex, titley, titlew, titleh);
        redTexture(red, beta, 0, 0, betaw, betah, betax, betay, betaw, betah);
        // redTexture(red, ver, 0, 0, verw, verh, verx, very, verw, verh);
        redTexture(red, playb, playbfw * playbf, 0, playbfw, playbh, playbx, playby, playbw, playbh);
        redTexture(red, optb, optbfw * optbf, 0, optbfw, optbh, optbx, optby, optbw, optbh);
        redTexture(red, moreb, morebfw * morebf, 0, morebfw, morebh, morebx, moreby, morebw, morebh);
        redTexture(red, exitb, exitbfw * exitbf, 0, exitbfw, exitbh, exitbx, exitby, exitbw, exitbh);
        SDL_RenderPresent(red);

        Uint64 delaytime = std::min(static_cast<Uint64>(0),(1000 / 60) - (SDL_GetTicks() - starttime));
        SDL_Delay(static_cast<Uint32>(delaytime));
    }

    SDL_DestroyTexture(title);
    SDL_DestroyTexture(beta);
    SDL_DestroyTexture(ver);
    SDL_DestroyTexture(moreb);
    SDL_DestroyTexture(playb);
    SDL_DestroyTexture(optb);
    SDL_DestroyTexture(exitb);
    return returntype;
}