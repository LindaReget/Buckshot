#include "h.h"
#include "state.h"

int getFrame(Player &e, Game &g, int i){
    int frame{0};
    int bf{0};
    Uint64 mill = SDL_GetTicks() - (i < 0 ? e.lstate : g.plstate[i]);
    Class type = i < 0 ? e.type : g.pclass[i];
    State state = i < 0 ? e.state : g.pstate[i];
    if(type == Class::shogun){
        if(state == State::ready){ frame = 0; }
        else if(state == State::block){
            bf = 1;
            if(mill > 40){ ++bf; }
            if(mill > 80){ ++bf; }
            if(mill > blockT[0]){ ++bf; }
            frame = bf;
        }
        else if(state == State::unblock){
            bf = 5;
            if(mill > 40){ ++bf; }
            if(mill > 80){ ++bf; }
            if(mill > unblockT[0]){ ++bf; }
            frame = bf;
        }
        else if(state == State::fire){
            bf = 21;
            if(mill > 35){ ++bf; }
            if(mill > 70){ ++bf; }
            if(mill > 105){ ++bf; }
            if(mill > 140){ ++bf; }
            if(mill > 175){ ++bf; }
            if(mill > 110){ ++bf; }
            if(mill > fireT[0]){ ++bf; }
            frame = bf;
        }
        else if(state == State::reload){
            bf = 9;
            if(mill > 100){ ++bf; }
            if(mill > 200){ ++bf; }
            if(mill > 300){ ++bf; }
            if(mill > 400){ ++bf; }
            if(mill > reloadT[0]){ ++bf; }
            frame = bf;
        }
        else if(state == State::chuck){
            bf = 15;
            if(mill > 150){ ++bf; }
            if(mill > 300){ ++bf; }
            if(mill > 450){ ++bf; }
            if(mill > 600){ ++bf; }
            if(mill > chuckT[0]){ ++bf; }
            frame = bf;
        }
    }
    return frame;
}

int setTintTexture(SDL_Texture *tex, const SDL_Color& color){
    Uint8 r = color.r;
    Uint8 g = color.g;
    Uint8 b = color.b;
    Uint8 a = color.a;
    if(!SDL_SetTextureColorMod(tex, r, g, b)){ SDL_Log("Error setting color mod, %d, %d, %d, %d: %s\n", r, g, b, a, SDL_GetError()); return 1; }
    if(!SDL_SetTextureAlphaMod(tex, a)){ SDL_Log("Error setting alpha mod, %d, %d, %d, %d: %s\n", r, g, b, a, SDL_GetError()); return 1; }
    return 0;
}

// Returns 0 for Ok, 1 for Error
int renderHandler(SDL_Renderer* red, Player &p, Game &g, Assets &a){
    if(!SDL_SetRenderDrawColor(red, 35, 35, 35, 255)){ SDL_Log("Error setting render color: %s", SDL_GetError()); return 1; }
    if(!SDL_RenderClear(red)){ SDL_Log("Error clearing renderer: %s", SDL_GetError()); return 1; }
    
    int tteamt{};
    int fteamt{};
    int tcountt{};
    int fcountt{};
    for(int i = 0; i < g.pcount; ++i){
        if(g.pteam[i] == p.team){ ++tteamt; }
        else{ ++fteamt; }
        if(g.pteam[i]){ ++tcountt; }
        else{ ++fcountt; }
    }

    const int buldim = 16;
    const int bulsize = 16 * MULTIPLIER;
    const int bulwidth = bulsize * p.mammo;
    int bulx = (WIDTH - bulwidth)/2;
    for(int i = 0; i < p.mammo; ++i){
        int res = redTexture(
            red, a.bullet,
            buldim * (i >= p.ammo), 0, buldim, buldim,
            bulx + (bulsize * i), HEIGHT - bulsize, bulsize, bulsize
        );
        if(res){ SDL_Log("Error in rendering bullets"); return 1; }
    }

    const int hwindow = HEIGHT * 0.8;
    const int wwindow = WIDTH * 1.0;
    const int dim = 64;
    const int size = dim * MULTIPLIER;
    int tteam{};
    int fteam{};
    bool ok{true};
    for(int i = 0; i < g.pcount; ++i){
        bool hit = (SDL_GetTicks() - g.hit[i] <= hitDur);
        bool team = g.pteam[i] == p.team;
        if(team){ ++tteam; }
        else{ ++fteam; }
        
        SDL_FlipMode mode = team ? SDL_FLIP_NONE : SDL_FLIP_HORIZONTAL;
        int dx = (team ? (WIDTH - wwindow)/2 : WIDTH - (WIDTH - wwindow)/2 - size) + (team ? -hit : hit)*3;
        int dy = team ? (hwindow / (tteamt + 1)) * tteam - size/2 + (HEIGHT - hwindow)/2 : (hwindow / (fteamt + 1)) * fteam - size/2 + (HEIGHT - hwindow)/2;
        int sx = getFrame(p, g, p.index == i ? -1 : i);
        int model = static_cast<int>(g.pclass[i]);
        if(hit){ if(setTintTexture(a.models[model], SDL_Color{255, 100, 100, 255})){ ok = false; break; } }
        if(redTexture(red, a.models[model], sx * dim, 0, dim, dim, dx, dy, size, size, 0.0, mode)){ ok = false; break; }
        if(hit){ if(setTintTexture(a.models[model], SDL_Color{255, 255, 255, 255})){ ok = false; break; } }
        if(fteam == g.target + 1 && !team)
        if(redRect(red, dx, dy, size, size, SDL_Color{255, 35, 35, 255}, true)){ ok = false; break; }

        const int barheight = 3 * MULTIPLIER;
        int barwidth = static_cast<int>(size * (static_cast<float>(g.phealth[i]) / g.pmhealth[i]));
        const int bary = dy - (3 * MULTIPLIER);
        if(redRect(red, dx, bary, barwidth, barheight, SDL_Color{255, 35, 35, 255})){ ok = false; break; }
    }
    if(!ok){
        SDL_Log("Error in render: %s", SDL_GetError());
        return 1;
    }
    for(int i = 0; i < g.oid.size(); ++i){ // If someone left with a bullet attached then overflow, remember to remove all bullets
        int x1{-1}, y1{-1}, x2{-1}, y2{-1};
        int tcount{}, fcount{};
        
        int w{};
        while(w <= g.oorigin[i]){ if(g.pteam[w]){ ++tcount; } else{ ++fcount; } ++w; } --w;
        x1 = g.pteam[w] == p.team ? (WIDTH - wwindow)/2 + size : WIDTH - (WIDTH - wwindow)/2 - size;
        y1 = (g.pteam[w] ? (hwindow / (tcountt + 1)) * tcount - size/2 + (HEIGHT - hwindow)/2 : (hwindow / (fcountt + 1)) * fcount - size/2 + (HEIGHT - hwindow)/2) + fireP[static_cast<int>(g.pclass[w])] * MULTIPLIER;

        w = 0; tcount = 0; fcount = 0;
        while(w <= g.otarget[i]){ if(g.pteam[w]){ ++tcount; } else{ ++fcount; } ++w; } --w;
        x2 = g.pteam[w] == p.team ? (WIDTH - wwindow)/2 + size : WIDTH - (WIDTH - wwindow)/2 - size;
        y2 = (g.pteam[w] ? (hwindow / (tcountt + 1)) * tcount - size/2 + (HEIGHT - hwindow)/2 : (hwindow / (fcountt + 1)) * fcount - size/2 + (HEIGHT - hwindow)/2) + fireP[static_cast<int>(g.pclass[w])] * MULTIPLIER;

        double perc = static_cast<double>(SDL_GetTicks() - g.olstate[i]) / bullT[static_cast<int>(g.otype[i])];
        int dx = (x2 - x1) * perc + x1;
        int dy = (y2 - y1) * perc + y1;
        SDL_FlipMode mode = g.pteam[w] != p.team ? SDL_FLIP_NONE : SDL_FLIP_HORIZONTAL;

        if(redTexture(red, a.tracer, 0, 0, a.tracer->w, a.tracer->h, dx, dy, a.tracer->w * MULTIPLIER, a.tracer->h * MULTIPLIER, 0.0, mode)){ ok = false; }
    }
    if(!ok){
        SDL_Log("Error rendering obj: %s", SDL_GetError());
        return 1;
    }
    else if(!SDL_RenderPresent(red)){ SDL_Log("Error in presenting render: %s", SDL_GetError()); return 1; }
    return 0;
}