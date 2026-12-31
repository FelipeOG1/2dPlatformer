#pragma once
#include <SDL3/SDL.h>
#include <string>
#include <sys/types.h>
#include <vector>

constexpr int SCREEN_WIDTH = 1280;
constexpr int SCREEN_HEIGHT = 960;

struct Vec2;
class Entity;
class Display {
   

public:
  SDL_Window* window = nullptr;
  SDL_Renderer* renderer = nullptr;
  
	Display(const char* window_name) {
		window = SDL_CreateWindow(window_name, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
		renderer = SDL_CreateRenderer(window, nullptr);
	}

    ~Display();
    void renderCircle(Vec2 center, float r, SDL_Color color);
    void renderPoint(float x, float y, SDL_Color color);
    bool showDebugText(const std::vector<std::pair<std::string, std::string>>& properties);
    void setDrawColor(SDL_Color color);
    void clear();
    void present();
    void drawRect(SDL_FRect rect, SDL_Color color);
    void renderTexture(SDL_FRect src, SDL_FRect dst, SDL_Texture* texture);
};
