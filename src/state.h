#ifndef STATE_HEADER
#define STATE_HEADER

#include <iostream>
#include <vector>
#include <SDL3/SDL.h>

enum class Class {
    shogun,
    demo, 
    riot,
    med,
    lite
};
enum class State {
    ready,
    block,
    unblock,
    fire,
    chuck,
    reload,
};
constexpr int hitDur = 35;
constexpr int fireP[] = { 34, 0, 0, 0, 0 };
constexpr int bullT[] = { 500, 1000 };
constexpr int blockT[] = { 120, 120, 200, 120, 50 };
constexpr int unblockT[] = { 120, 120, 200, 200, 50 };
constexpr int fireT[] = { 250, 450, 300, 200, 75 };
constexpr int prereloadT[] = { 1000, 3000, 1250, 1000, 250 };
constexpr int reloadT[] = { 500, 500, 750, 1750, 1000 };
constexpr int chuckT[] = { 500, 0, 750, 0, 0 };

struct Keys {
    SDL_Keycode fire{};
    SDL_Keycode block{};
    SDL_Keycode up{};
    SDL_Keycode down{};
};
struct Player {
    std::string id{};
    Class type{};
    int health{};
    int mhealth{};
    int index{};
    bool team{};
    int ammo{};
    int mammo{};
    bool chucked{};
    State state{};
    Uint64 lstate{};
    Uint64 timeoffset{};
};
struct Game {
    int target{};
    int pcount{};
    std::vector<Uint64> fireTimes{};
    std::vector<int> fireTypes{};
    std::vector<Uint64> hit{};
    std::vector<int> otype{};
    std::vector<int> otarget{};
    std::vector<int> oorigin{};
    std::vector<Uint64> olstate{};
    std::vector<std::string> oid{};
    std::vector<int> phealth{};
    std::vector<int> pmhealth{};
    std::vector<Class> pclass{};
    std::vector<bool> pteam{};
    std::vector<State> pstate{};
    std::vector<Uint64> plstate{};
};
struct Assets {
	SDL_Texture* models[5]{};
	SDL_Texture* tracer{};
	SDL_Texture* bullet{};
};

int loadAssets(SDL_Renderer* red, Assets &a);
int loadGame(SDL_Renderer* red, Socket &sock, Player& p, Game &g);
int loadKeys(SDL_Renderer* red, Keys &k);
int renderHandler(SDL_Renderer* red, Player &e, Game &g, Assets &a);
int inputHandler(Keys &k);
int sockHandler(Socket &sock, Player &p, Game &g);
int INFOHandler(Player &p, Game &g, nlohmann::json &data);

#endif