#include "h.h"
#include "state.h"

// Returns 0 for Quit, 1 for Error, 2 for Back
int playHandler(SDL_Window* win, SDL_Renderer* red){
    int returntype{0};
    Player player{};
    Game game{};
    Assets assets{};
    Keys keys{};

    int ptsize = 10 * MULTIPLIER;
    TTF_Font* winf;
    if(genFont(winf, "assets/winfont.ttf", ptsize)){ return 1; }

    SDL_Texture* load = genFontTexture(red, winf, SDL_Color{255, 255, 255, 255}, "Connecting to Server");
    if(load == nullptr){ return 1; }
    int loadw = load->w;
    int loadh = load->h;
    int loadx = (WIDTH - loadw)/2;
    int loady = (HEIGHT - loadh)/2;

    SDL_SetRenderDrawColor(red, 0, 0, 0, 255);
    SDL_RenderClear(red);
    redTexture(red, load, 0, 0, loadw, loadh, loadx, loady, loadw, loadh);
    SDL_RenderPresent(red);

    const std::string url = "ws://127.0.0.1:8787";
    Socket sock{url};
    if(!sock.getState()){ SDL_Log("Failure to connect to server, %s\n", url.c_str()); return 1; }
    SDL_DestroyTexture(load);
    TTF_CloseFont(winf);

    int lgres = loadGame(red, sock, player, game);
    if(lgres == 0){ return lgres; }
    else if(lgres == 1){ SDL_Log("Error in loadGame\n"); return lgres; }
    else if(lgres == 2){ return lgres; }

    int lares = loadAssets(red, assets);
    if(lares == 1){ SDL_Log("Error in loadAssets\n"); return lares; }

    int lkres = loadKeys(red, keys);
    if(lkres == 1){ SDL_Log("Error in loadKeys\n"); return lkres; }

    bool running{true};
    while(running){
        if(player.state != State::ready){
            Uint64 mill = SDL_GetTicks() - player.lstate;
            int type = static_cast<int>(player.type);
            if(player.state == State::unblock && mill > unblockT[type]){ player.lstate = SDL_GetTicks(); player.state = State::ready; }
            else if(player.state == State::fire && mill > fireT[type]){ player.lstate = SDL_GetTicks(); player.state = State::ready; }
            else if(player.state == State::reload && mill > reloadT[type]){
                player.ammo += 1;
                player.lstate = SDL_GetTicks();
                player.state = player.ammo < player.mammo ? State::reload : State::ready;
                nlohmann::json msg{};
                msg["act"] = "ACTION";
                msg["action"] = "RELOAD";
                sock.sendStr(msg.dump());
            }
            else if(player.state == State::chuck && mill > chuckT[type]){
                player.chucked = true;
                player.lstate = SDL_GetTicks();
                player.state = State::ready;
                nlohmann::json msg{};
                msg["act"] = "ACTION";
                msg["action"] = "CHUCK";
                sock.sendStr(msg.dump());
            }
        }
        else if(player.state == State::ready && (player.ammo < player.mammo || !player.chucked)){
            Uint64 mill = SDL_GetTicks() - player.lstate;
            int type = static_cast<int>(player.type);
            if(!player.chucked && (player.type == Class::shogun || player.type == Class::riot)){
                player.state = State::chuck;
                player.lstate = SDL_GetTicks();
                nlohmann::json msg{};
                msg["act"] = "ACTION";
                msg["action"] = "PRECHUCK";
                sock.sendStr(msg.dump());
            }
            else if(mill > prereloadT[type]){
                player.state = State::reload;
                player.lstate = SDL_GetTicks();
                nlohmann::json msg{};
                msg["act"] = "ACTION";
                msg["action"] = "PRERELOAD";
                sock.sendStr(msg.dump());
            }
        }

        if(renderHandler(red, player, game, assets)){ SDL_Log("Error in renderHandler\n"); returntype = 1; break; }
        
        int IHres = inputHandler(keys);
        if(IHres == 1){ SDL_Log("Error in inputHandler\n"); returntype = 1; break; }
        else if(IHres == 2){ returntype == 0; break; }
        else if(IHres == 3 && player.state != State::block && player.state != State::fire && player.state != State::unblock){
            player.state = State::block;
            player.lstate = SDL_GetTicks();
            nlohmann::json msg{};
            msg["act"] = "ACTION";
            msg["action"] = "BLOCK";
            sock.sendStr(msg.dump());
        }
        else if(IHres == 4 && player.state == State::block){
        if(SDL_GetTicks() - player.lstate > blockT[static_cast<int>(player.type)]){
            player.state = State::unblock;
            player.lstate = SDL_GetTicks();
            nlohmann::json msg{};
            msg["act"] = "ACTION";
            msg["action"] = "UNBLOCK";
            sock.sendStr(msg.dump());
        }}
        else if(IHres == 5 && player.state != State::fire && player.state != State::block && player.state != State::unblock && (player.chucked || !(player.type == Class::shogun || player.type == Class::riot)) && player.ammo > 0){
            player.state = State::fire;
            player.lstate = SDL_GetTicks();
            int count{};
            int i{};
            bool ok{true};
            while(count < game.target + 1){
                if(i >= game.pcount){ ok = false; break; }
                if(game.pteam[i] != player.team){ ++count; }
                ++i;
            }
            if(ok){
                nlohmann::json msg{};  
                msg["act"] = "ACTION";
                msg["action"] = "FIRE";
                msg["target"] = --i;
                sock.sendStr(msg.dump());
            }
        }
        else if(IHres == 6){ game.target = std::max(0, game.target - 1); }
        else if(IHres == 7){ 
            int tcount{};
            int fcount{};
            for(int i = 0 ; i < game.pcount; ++i){
                if(game.pteam[i] == player.team){ ++tcount; }
                else{ ++fcount; }
            }
            game.target = std::min(fcount - 1, game.target + 1);
        }
        
        for(int i = 0; i < game.fireTimes.size(); ++i){
            if(SDL_GetTicks() >= game.fireTimes[i] + bullT[game.fireTypes[i]]){
                nlohmann::json msg{};
                sock.sendStr("/UPDATE");
                game.fireTimes.erase(game.fireTimes.begin() + i);
                game.fireTypes.erase(game.fireTypes.begin() + i);
                --i;
            }
        }
        
        int SHres = sockHandler(sock, player, game);
        if(SHres == 1){ SDL_Log("Error in sockHanlder"); returntype = 1; break;}
    }


    // Remember to destroy assets
    return returntype;
}