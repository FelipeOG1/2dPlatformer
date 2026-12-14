#include "Display.hpp"
#include "Entity.hpp"
#include "Camera.hpp"
#include "Vec2.hpp"
#include "string"
#include "Colors.hpp"
#include <SDL3/SDL_render.h>



Display::~Display() {
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
}

bool Display::showDebugText(
    const std::vector<std::pair<std::string, std::string>>& properties
) {
    for (int i = 0, gap = 30; i < properties.size(); i++, gap += 15) {
        SDL_RenderDebugText(renderer, 10.0f, gap, properties[i].first.c_str());
        SDL_RenderDebugText(renderer, 150.0f, gap, properties[i].second.c_str());
    }

    return true;
}

void Display::drawRect(SDL_FRect rect, SDL_Color color) {
    setDrawColor(color);
    SDL_RenderRect(this->renderer, &rect); 
}

void Display::setDrawColor(SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
}

void Display::clear() {
    setDrawColor(Colors::BLACK);
    SDL_RenderClear(renderer);
}

void Display::present() {
    SDL_RenderPresent(renderer);
}
