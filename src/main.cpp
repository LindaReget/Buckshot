#include "h.h"
#include <SDL3/SDL_main.h>

int RES = 1;
int WIDTH = 800;
int HEIGHT = 480;
bool FULLSCREEN = false;
float MULTIPLIER = 2.0;

int genWin(SDL_Window*& win, SDL_Renderer*& red){
    win = SDL_CreateWindow("Buckshot", WIDTH, HEIGHT, SDL_WINDOW_HIDDEN);
    if(win == nullptr){ SDL_Log("Error creating window: %s\n", SDL_GetError()); return 1; }
    red = SDL_CreateRenderer(win, nullptr);
    if(red == nullptr){ SDL_Log("Error creating renderer: %s\n", SDL_GetError()); return 1; }
    SDL_ShowWindow(win);
    return 0;
}
int genFont(TTF_Font*& font, const std::string& path, int size){
    std::string abpath = SDL_GetBasePath() + path;
    font = TTF_OpenFont(abpath.c_str(), static_cast<float>(size));
    if(font == nullptr){ SDL_Log("Error loading font, %s: %s\n", path.c_str(), SDL_GetError()); return 1; }
    if(!TTF_SetFontSizeDPI(font, size, 72, 72)){ SDL_Log("Error setting DPI, %s: %s", path.c_str(), SDL_GetError()); return 1; }
    return 0;
}
SDL_Texture* genTexture(SDL_Renderer* red, const std::string &path){
    SDL_Texture* tex = IMG_LoadTexture(red, path.c_str());
    if(tex == nullptr){ SDL_Log("Error loading file, %s: %s\n", path.c_str(), SDL_GetError()); return nullptr; }
    if(!SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST)){ SDL_Log("Error setting scale of, %s: %s\n", path.c_str(), SDL_GetError()); return nullptr; }
    else{ return tex; }
}
SDL_Texture* genFontTexture(SDL_Renderer* red, TTF_Font* font, const SDL_Color &color, const std::string &string){
    SDL_Surface* surface = TTF_RenderText_Blended(font, string.c_str(), 0, color);
    if(surface == nullptr){ SDL_Log("Error rendering text, %s: %s\n", string.c_str(), SDL_GetError()); return nullptr; }
    SDL_Texture* tex = SDL_CreateTextureFromSurface(red, surface);
    SDL_DestroySurface(surface);
    if(tex == nullptr){ SDL_Log("Error creating texture from surface text, %s: %s\n", string.c_str(), SDL_GetError()); return nullptr; }
    if(!SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST)){ SDL_Log("Error setting scale of texture text, %s: %s\n", string.c_str(), SDL_GetError()); return nullptr; }
    else{ return tex; }
}
int redTexture(SDL_Renderer* red, SDL_Texture* tex, int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2, double deg, SDL_FlipMode mode){
    SDL_FRect* src = new SDL_FRect{static_cast<float>(x1), static_cast<float>(y1), static_cast<float>(w1), static_cast<float>(h1)};
    SDL_FRect* dst = new SDL_FRect{static_cast<float>(x2), static_cast<float>(y2), static_cast<float>(w2), static_cast<float>(h2)};
    return !SDL_RenderTextureRotated(red, tex, src, dst, deg, nullptr, mode);
}
int redRect(SDL_Renderer* red, int x, int y, int w, int h, const SDL_Color &color, bool hollow){
    SDL_FRect rect{static_cast<float>(x), static_cast<float>(y), static_cast<float>(w), static_cast<float>(h)};
    Uint8 r, g, b, a;
    SDL_GetRenderDrawColor(red, &r, &g, &b, &a);
    if(!SDL_SetRenderDrawColor(red, color.r, color.g, color.b, color.a)){ return 1; }
    if(hollow){ if(!SDL_RenderRect(red, &rect)){ return 1; } }
    else{ if(!SDL_RenderFillRect(red, &rect)){ return 1; } }
    if(!SDL_SetRenderDrawColor(red, r, g, b, a)){ return 1; }
    return 0;
}

int main(int argc, char* args[]){
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    SDL_Window* win;
    SDL_Renderer* red;
    if(genWin(win, red)){ return 1; }

    int mode = 0;
    while(true){
        if(mode == 0){
            int res = titleHandler(win, red);
            if(res == 0){ break; }
            else if(res == 1){ SDL_Log("Error in titleHanlder\n"); break; }
            else if(res == 2){ mode = 1; }
            else if(res == 3){ mode = 2; }
            else if(res == 4){ mode = 3; }
        }
        else if(mode == 1){
            int res = optionHandler(win, red);
            if(res == 0){ break; }
            else if(res == 1){ SDL_Log("Error in optionHandler\n"); break; }
            else if(res == 2){ mode = 0; }
            else if(res == 3){ continue; }
        }
        else if(mode == 2){
            // More handler
        }
        else if(mode == 3){
            int res = playHandler(win, red);
            if(res == 0){ break; }
            else if(res == 1){ SDL_Log("Error in playHanlder"); break; }
            else if(res == 2){ mode = 0; }
        }
    }

    SDL_DestroyRenderer(red);
    SDL_DestroyWindow(win);
    SDL_Quit();
    TTF_Quit();
    return 0;
}