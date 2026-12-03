#include "Display.hpp"
#include "Entity.hpp"
#include "Camera.hpp"
#include "Vec2.hpp"
#include "Colors.hpp"


Display::~Display() {
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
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
