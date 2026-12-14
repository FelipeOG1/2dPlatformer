#pragma once
#include "Colors.hpp"
struct Tile {
  int row;
  int col;
  bool isSolid;
  SDL_Color color;
};
