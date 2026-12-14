#pragma once
#include <SDL3/SDL.h>
#include <string>
#include <vector>
constexpr int SCREEN_WIDTH = 1280;
constexpr int SCREEN_HEIGHT = 960;


class Entity;
class Display {
private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

public:
	Display(const char* window_name) {
		window = SDL_CreateWindow(window_name, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
		renderer = SDL_CreateRenderer(window, nullptr);
	}

    ~Display();

    
    bool showDebugText(const std::vector<std::pair<std::string, std::string>>& properties);
    void setDrawColor(SDL_Color color);
    void clear();
    void present();
    void drawRect(SDL_FRect rect, SDL_Color color);
    SDL_Renderer* get_render() const { return renderer; }
};
