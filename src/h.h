#ifndef H_HEADER
#define H_HEADER

#include <SDL3/SDL.h>
#include <SDL3IMG/SDL_image.h>
#include <SDL3TTF/SDL_ttf.h>
#include <curl/include/curl/curl.h>
#include <nlohmann/json.hpp>
#include <vector>
#include <iostream>

extern int RES;
extern int WIDTH;
extern int HEIGHT;
extern bool FULLSCREEN;
extern float MULTIPLIER;

class Socket {
	private:
		CURL *curl = curl_easy_init();
		char buffer[4096];
		std::vector<std::string> pre{};
		std::vector<std::string> msg{};
		std::vector<bool> fin{};
		bool ok{};
		std::string url{};
	public:
		Socket(std::string url);
		~Socket();
		void close();
		bool getState();
		void sendStr(std::string str);
		void poll();
		std::string consume();
		int remaining();
};

int playHandler(SDL_Window* win, SDL_Renderer* red);
int titleHandler(SDL_Window* win, SDL_Renderer* red);
int optionHandler(SDL_Window* win, SDL_Renderer* red);
SDL_Texture* genTexture(SDL_Renderer* red, const std::string &path);
SDL_Texture* genFontTexture(SDL_Renderer* red, TTF_Font* font, const SDL_Color &color, const std::string &string);
int genFont(TTF_Font*& font, const std::string& path, int size);
int redTexture(SDL_Renderer* red, SDL_Texture* tex, int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2, double deg = 0.0, SDL_FlipMode mode = SDL_FLIP_NONE);
int redRect(SDL_Renderer* red, int x, int y, int w, int h, const SDL_Color &color, bool hollow = false);

#endif