#pragma once
#include <SDL3/SDL.H>
#include <string>
#include <iostream>
#include "Constants.hpp"

constexpr float FRAME_WIDTH = 128.0f;
constexpr float FRAME_HEIGHT = 160.0f;
constexpr float SPRITEOFFSET = 30.0f;
const float RENDER_WIDTH = FRAME_WIDTH * GameConfig::RENDER_SCALE;
const float RENDER_HEIGHT = FRAME_HEIGHT * GameConfig::RENDER_SCALE;

  
struct Sprite {
  SDL_Texture* texture;
  int currentFrame;
  SDL_Surface* surface;
  int n_frames;
  
  Sprite() : texture(nullptr), currentFrame(0), surface(nullptr), n_frames(0) {}
  
  Sprite(std::string_view assetDir, SDL_Renderer* renderer, int n_frames) : texture(nullptr), currentFrame(0), surface(nullptr), n_frames(n_frames) {
    //TODO decide how to handle errors.
    SDL_Surface* surface = SDL_LoadPNG(assetDir.data());
    this->texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture) std::cout << assetDir << " " << "loaded";
      
  }
  
  ~Sprite() {
    SDL_DestroySurface(this->surface);
  }
  
};
