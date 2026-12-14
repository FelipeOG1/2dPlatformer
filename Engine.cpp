#include "Engine.hpp"
#include "Player.hpp"
#include "Constants.hpp"
#include "Camera.hpp"
#include <SDL3/SDL.H>
#include <exception>

namespace Engine {
    std::pair<int, int> getTilePosition(Entity* entity) {
      int row = static_cast<int>(entity->tc.worldPosition.y) / GameConfig::TILE_SIZE;
      int col = static_cast<int>(entity->tc.worldPosition.x) / GameConfig::TILE_SIZE;
      return { row, col };
    }

    bool Collision::goingToColideRect(
        const SDL_FRect& rect1,
        const SDL_FRect& rect2
    ) {
        return (
            rect1.x < rect2.x + rect2.w &&
            rect1.x + rect1.w > rect2.x &&
            rect1.y < rect2.y + rect2.h &&
            rect1.y + rect1.h > rect2.y
           );
    }
    
    Entity* Collision::goingToColide(
        Entity* entity,
        float dx,
        float dy,
        const std::vector<Entity*>& entities
    ) {
        SDL_FRect entityRect = entity->getColisionBox();

        entityRect.x += dx;
        entityRect.y += dy;

        for (const auto& otherEntity : entities) {
            if (otherEntity == entity || !otherEntity->isActive())
                continue;

            SDL_FRect otherRect = otherEntity->getColisionBox();

            if (goingToColideRect(entityRect, otherRect)) {
                return otherEntity;
            }
        }

        return nullptr;
    }

  bool Collision::colidingWithTile(
      Entity* entity,
      float dx,
      float dy,
      int map[GameConfig::MAP_HEIGHT][GameConfig::MAP_WIDTH]
  ) {
      std::pair<int, int> currentTile = getTilePosition(entity);
      auto entityHitBox = entity->getColisionBox();

      SDL_FRect projectedHitBox = entityHitBox;
      projectedHitBox.x += dx;
      projectedHitBox.y += dy;

      int top{currentTile.first - 1};
      int bottom{currentTile.first + 1};
      int right{currentTile.second + 1};
      int left{currentTile.second - 1};

      std::array<std::pair<int, int>, 4> directions{
          std::make_pair(top, currentTile.second),
          std::make_pair(bottom, currentTile.second),
          std::make_pair(currentTile.first, right),
          std::make_pair(currentTile.first, left)
      };

      auto fromTileToRect = [](int row, int col) -> SDL_FRect {
          const int tSize = GameConfig::TILE_SIZE;

          return {
              static_cast<float>(col * tSize),
              static_cast<float>(row * tSize),
              static_cast<float>(tSize),
              static_cast<float>(tSize)
          };
      };

      for (const auto& direction : directions) {
          int row = direction.first;
          int col = direction.second;

          if (row < 0 || row >= GameConfig::MAP_HEIGHT ||
              col < 0 || col >= GameConfig::MAP_WIDTH) {
              continue;
          }

          if (map[row][col] == 1) {
              SDL_FRect tileRect = fromTileToRect(row, col);

              if (goingToColideRect(projectedHitBox, tileRect)) {
                  return true;
              }
          }
      }

      return false;
  }       
  
}
