// #include "h.h"

// class LTexture {
//     private:
//         SDL_Texture* mTexture;
//         int mWidth;
//         int mHeight;
//     public:
//         LTexture();
//         ~LTexture();
//         bool loadFile(std::string path);
//         void destroy();
//         void render(float x, float y, SDL_FRect* clip, float w, float h, double degrees, SDL_FPoint* center, SDL_FlipMode flipMode);
//         bool loadText(std::string path, SDL_Color color);
//         void setColor(Uint8 r, Uint8 g, Uint8 b);
//         void setBlending(SDL_BlendMode mode);
//         void setAlpha(Uint8 a);
//         int getHeight();
//         int getWidth();
//         bool isLoaded();
// };
// class LButton {
//     private:
//         enum class ButtonSprite{
//             MouseOut = 0,
//             MouseOverMotion = 1,
//             MouseDown = 2, 
//             MouseUp = 3,
//         };
//         SDL_FPoint pos;
//         ButtonSprite curr;
//     public:
//         static constexpr int BWIDTH = 300;
//         static constexpr int BHEIGHT = 200;
//         LButton();
//         void setPosition(float x, float y);
//         void handleEvent(SDL_Event *e);
//         void render();        
// };
// class LTimer {
//     private:
//         Uint64 starttime{};
//         Uint64 pausetime{};
//         bool started{};
//         bool paused{};
//     public:
//         LTimer();
//         void start();
//         void stop();
//         void pause();
//         void unpause();
//         Uint64 getTimeNS();
//         bool isStarted();
//         bool isPaused();
// };
// class Dot {
//     private:
//         int xpos{}, ypos{};
//         int dx{}, dy{};
//     public:
//         static constexpr int DW = 20;
//         static constexpr int DH = 20;
//         static constexpr int VEL = 10;
//         Dot();
//         void handleEvent(SDL_Event &e);
//         void move();
//         void render(SDL_FRect cam);
//         int getPosX();
//         int getPosY();
// };

// SDL_Window* Window{nullptr};
// SDL_Renderer* Renderer{nullptr};
// LTexture DotTexture, BgTexture;
// TTF_Font* Font;
// constexpr int WIDTH = 600;
// constexpr int HEIGHT = 400;
// constexpr int LWIDTH = 1280;
// constexpr int LHEIGHT = 960;
// constexpr int FPS = 60;

// LTexture::LTexture() : mTexture{nullptr}, mWidth{0}, mHeight{0}{};
// LTexture::~LTexture(){ destroy(); };
// bool LTexture::loadFile(std::string path){
//         destroy();
//         SDL_Surface* Surface = IMG_Load(path.c_str());
//         if(Surface == nullptr){ SDL_Log("Failed loading img %s, error: %s\n", path.c_str(), SDL_GetError()); }
//         else{
//             if(!SDL_SetSurfaceColorKey(Surface, true, SDL_MapSurfaceRGB(Surface, 0xff, 0xff, 0xff))){
//                 SDL_Log("Unable to color key, error: %s", SDL_GetError());
//             }
//             else{
//                 mTexture = SDL_CreateTextureFromSurface(Renderer, Surface);
//                 if(mTexture == nullptr){ SDL_Log("Unable to create texture, error: %s", SDL_GetError()); }
//                 else{
//                     // SDL_SetTextureScaleMode(mTexdture, SDL_SCALEMODE_NEAREST);
//                     mWidth = Surface->w;
//                     mHeight = Surface->h;
//                 }
//             }
//             SDL_DestroySurface(Surface);
//         }
//         return mTexture != nullptr;
//     }
// void LTexture::destroy(){
//     SDL_DestroyTexture(mTexture);
//     mWidth = 0;
//     mHeight = 0;
//     mTexture = nullptr;
// };
// void LTexture::render(float x, float y, SDL_FRect* clip, float w, float h, double degrees, SDL_FPoint* center, SDL_FlipMode flipMode){
//     SDL_FRect dstRect{x, y, static_cast<float>(mWidth), static_cast<float>(mHeight)};
//     if(clip != nullptr){ dstRect.w = clip->w; dstRect.h = clip->h; }
//     if(w > 0){ dstRect.w = w; }
//     if(h > 0){ dstRect.h = h; }
//     SDL_RenderTextureRotated(Renderer, mTexture, clip, &dstRect, degrees, center, flipMode);
// };
// bool LTexture::loadText(std::string string, SDL_Color color){
//     destroy();
//     SDL_Surface* surface = TTF_RenderText_Blended(Font, string.c_str(), 0, color);
//     if(surface == nullptr){ SDL_Log("Failed creating text, error %s", SDL_GetError()); }
//     else{
//         mTexture = SDL_CreateTextureFromSurface(Renderer, surface);
//         if(mTexture == nullptr){ SDL_Log("Failed creating texture of text, error: %s", SDL_GetError()); }
//         else{
//             mWidth = surface->w;
//             mHeight = surface->h;
//         }
//         SDL_DestroySurface(surface);
//     }
//     return mTexture != nullptr;
// }
// void LTexture::setColor(Uint8 r, Uint8 g, Uint8 b){ SDL_SetTextureColorMod(mTexture, r, g, b); }
// void LTexture::setBlending(SDL_BlendMode mode){ SDL_SetTextureBlendMode(mTexture, mode); }
// void LTexture::setAlpha(Uint8 a){ SDL_SetTextureAlphaMod(mTexture, a); }
// int LTexture::getHeight(){ return mHeight; };
// int LTexture::getWidth(){ return mWidth; };
// bool LTexture::isLoaded(){ return mTexture != nullptr; };

// LButton::LButton(): pos{0, 0}, curr{ButtonSprite::MouseOut}{}
// void LButton::setPosition(float x, float y){ pos.x = x; pos.y = y; }
// void LButton::handleEvent(SDL_Event *e){
//     if(e->type == SDL_EVENT_MOUSE_MOTION || e->type == SDL_EVENT_MOUSE_BUTTON_DOWN || e->type == SDL_EVENT_MOUSE_BUTTON_UP){
//         float x{-1};
//         float y{-1};
//         SDL_GetMouseState(&x, &y);
//         bool inside = true;
//         if(x < pos.x || y < pos.y){ inside = false; }
//         if(x > pos.x + BWIDTH || y > pos.y + BHEIGHT){ inside = false; }
//         if(!inside){ curr = ButtonSprite::MouseOut; }
//         else{
//             if(e->type == SDL_EVENT_MOUSE_MOTION){ curr = ButtonSprite::MouseOverMotion; }
//             else if(e->type == SDL_EVENT_MOUSE_BUTTON_DOWN){ curr = ButtonSprite::MouseDown; }
//             else if(e->type == SDL_EVENT_MOUSE_BUTTON_UP){ curr = ButtonSprite::MouseUp; }
//         }
//     }
// }
// void LButton::render(){
//     SDL_FRect clips[]{
//         {0, 0 * BHEIGHT, BWIDTH, BHEIGHT},
//         {0, 1 * BHEIGHT, BWIDTH, BHEIGHT},
//         {0, 2 * BHEIGHT, BWIDTH, BHEIGHT},
//         {0, 3 * BHEIGHT, BWIDTH, BHEIGHT},
//     };
//     // Buttons.render(pos.x, pos.y, &clips[static_cast<int>(curr)], BWIDTH, BHEIGHT, 0, nullptr, SDL_FLIP_NONE);
// }

// LTimer::LTimer(): starttime{0}, pausetime{0}, started{false}, paused{false}{};
// void LTimer::start(){
//     started = true;
//     paused = false;
//     starttime = SDL_GetTicksNS();
//     pausetime = 0;
// }
// void LTimer::stop(){
//     started = false;
//     paused = false;
//     starttime = 0; 
//     pausetime = 0;
// }
// void LTimer::pause(){
//     if(started && !paused){
//         paused = true;
//         pausetime = SDL_GetTicksNS() - starttime;
//         starttime = 0;
//     }
// }
// void LTimer::unpause(){
//     if(started && paused){
//         paused = false;
//         starttime = SDL_GetTicksNS() - pausetime;
//         pausetime = 0;
//     }
// }
// Uint64 LTimer::getTimeNS(){
//     Uint64 time{};
//     if(started){
//         if(paused){ time = pausetime; }
//         else{ time = SDL_GetTicksNS() - starttime; }
//     }
//     return time;
// }
// bool LTimer::isPaused(){ return paused; }
// bool LTimer::isStarted(){ return started; }

// Dot::Dot() : xpos{}, ypos{}, dx{}, dy{}{};
// void Dot::handleEvent(SDL_Event &e){
//     if(e.type == SDL_EVENT_KEY_DOWN && e.key.repeat == 0){
//         if(e.key.key == SDLK_UP){ dy -= VEL; }
//         else if(e.key.key == SDLK_DOWN){ dy += VEL; }
//         else if(e.key.key == SDLK_LEFT){ dx -= VEL; }
//         else if(e.key.key == SDLK_RIGHT){ dx += VEL; }
//     }
//     else if(e.type == SDL_EVENT_KEY_UP && e.key.repeat == 0){
//         if(e.key.key == SDLK_UP){ dy += VEL; }
//         else if(e.key.key == SDLK_DOWN){ dy -= VEL; }
//         else if(e.key.key == SDLK_LEFT){ dx += VEL; }
//         else if(e.key.key == SDLK_RIGHT){ dx -= VEL; }
//     }
// }
// void Dot::move(){
//     xpos += dx;
//     ypos += dy;
//     if(xpos < 0 || xpos + DW > LWIDTH){ xpos -= dx; }
//     if(ypos < 0 || ypos + DH > LHEIGHT){ ypos -= dy; }
// }
// void Dot::render(SDL_FRect cam){
//     DotTexture.render(static_cast<float>(xpos) - cam.x, static_cast<float>(ypos) - cam.y, nullptr, DW, DH, 0, nullptr, SDL_FLIP_NONE);
// }
// int Dot::getPosX(){ return xpos; }
// int Dot::getPosY(){ return ypos; }

// bool init(){
//     bool done{true};
//     if(!SDL_Init(SDL_INIT_VIDEO)){ SDL_Log("Failed init, error: %s\n", SDL_GetError()); done = false; }
//     else{
//         if(!SDL_CreateWindowAndRenderer("Window", WIDTH, HEIGHT, 0, &Window, &Renderer)){
//             SDL_Log("Failed creating window, error: %s", SDL_GetError());
//             done = false;
//         }
//         else{
//             if(!SDL_SetRenderVSync(Renderer, 1)){ SDL_Log("Failed to enable VSync, error: %s", SDL_GetError()); done = false; }
//             if(!TTF_Init()){ SDL_Log("Failed init of TTF, error %s", SDL_GetError()); done = false; }
//         }
//     }
//     return done;
// }
// bool loadMedia(){
//     bool done{true};
//     std::string fontfile = "08-true-type-fonts/lazy.ttf";
//     Font = TTF_OpenFont(fontfile.c_str(), 29);
//     if(Font == nullptr){
//         SDL_Log("Failed opening font file %s, error: %s", fontfile.c_str(), SDL_GetError());
//         done = false;
//     }
//     if(!DotTexture.loadFile("13-motion/dot.png")){
//         SDL_Log( "Unable to load file\n");
//         done = false;
//     }
//     if(!BgTexture.loadFile("18-scrolling/background.png")){
//         SDL_Log("Unable to load file\n");
//         done = false;
//     }
//     return done;
// }
// void close(){
//     DotTexture.destroy();
//     SDL_DestroyRenderer(Renderer);
//     SDL_DestroyWindow(Window);
//     SDL_Quit();
// }

// int min(int argc, char* args[]){
//     if(!init()){ return 1; }
//     else if(!loadMedia()){ return 2; }
//     else{
//         bool running{true};
//         SDL_Event e;
//         SDL_zero(e);
//         SDL_SetRenderDrawColor(Renderer, 255, 255, 255, 255);
//         LTimer timer{};
//         Dot dot{};
//         SDL_FRect camera{0, 0, WIDTH, HEIGHT};
//         while(running){
//             timer.start();
//             while(SDL_PollEvent(&e) == true){
//                 if(e.type == SDL_EVENT_QUIT){ running = false; }
//                 dot.handleEvent(e);
//             }
//             dot.move();
//             camera.x = static_cast<float>(dot.getPosX() + Dot::DW/2 - WIDTH/2);
//             camera.y = static_cast<float>(dot.getPosY() + Dot::DH/2 - HEIGHT/2);
//             if(camera.x < 0){ camera.x = 0; }
//             if(camera.x + camera.w > LWIDTH){ camera.x = LWIDTH - camera.w; }
//             if(camera.y < 0){ camera.y = 0; }
//             if(camera.y + camera.h > LHEIGHT){ camera.y = LHEIGHT - camera.h; }

//             SDL_RenderClear(Renderer);
//             BgTexture.render(0, 0, &camera, WIDTH, HEIGHT, 0, nullptr, SDL_FLIP_NONE);
//             dot.render(camera);
//             SDL_RenderPresent(Renderer);

//             const Uint64 NSFPS = 1000000000 / FPS;
//             auto time = timer.getTimeNS();
//             if(time < NSFPS){
//                 Uint64 sleeptime = NSFPS - time;
//                 SDL_DelayNS(sleeptime);
//             }
//         }
//     }
//     close();
//     return 0;
// }