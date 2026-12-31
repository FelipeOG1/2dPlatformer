#include "Display.hpp"
#include "Entity.hpp"
#include "Camera.hpp"
#include "Vec2.hpp"
#include "string"
#include "Colors.hpp"
#include <SDL3/SDL_clipboard.h>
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

void Display::renderCircle(Vec2 center, float r, SDL_Color color) {
  
  setDrawColor(Colors::GREEN);
  
  // Bresenham's circle algorithm
  // e = (x + 1, y)
  // se (right and down) (x + 1 , y - 1)
  // dp = decision point
  
  float x{0.0f}, y{r};
  
  // render center
  SDL_RenderPoint(renderer, center.x + x, center.y + y);
  SDL_RenderPoint(renderer, center.x - x, center.y + y);
  SDL_RenderPoint(renderer, center.x + x, center.y - y);
  SDL_RenderPoint(renderer, center.x - x, center.y - y);

  SDL_RenderPoint(renderer, center.x + y, center.y + x);
  SDL_RenderPoint(renderer, center.x - y, center.y + x);
  SDL_RenderPoint(renderer, center.x + y, center.y - x);
  SDL_RenderPoint(renderer, center.x - y, center.y - x);


  for (float dp{1.0f - r}; x <= y;) {
    if (dp < 0) {
      dp = dp + 2.0f*x + 3.0f;
      x += 1.0f;
    } else {
      dp = dp + 2.0f*(x - y) + 5.0f;
      x += 1.0f; y -= 1.0f;
    }
    setDrawColor(color);
    SDL_RenderPoint(renderer, center.x + x, center.y + y);
    SDL_RenderPoint(renderer, center.x - x, center.y + y);
    SDL_RenderPoint(renderer, center.x + x, center.y - y);
    SDL_RenderPoint(renderer, center.x - x, center.y - y);

    SDL_RenderPoint(renderer, center.x + y, center.y + x);
    SDL_RenderPoint(renderer, center.x - y, center.y + x);
    SDL_RenderPoint(renderer, center.x + y, center.y - x);
    SDL_RenderPoint(renderer, center.x - y, center.y - x);
    
  }
 
}
void Display::renderPoint(float x, float y, SDL_Color color) {
  setDrawColor(color);
  SDL_RenderPoint(renderer, x, y);
}
void Display::renderTexture(SDL_FRect src, SDL_FRect dst, SDL_Texture* texture) {
  SDL_RenderTexture(this->renderer, texture, &src, &dst);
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

