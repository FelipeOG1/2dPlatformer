#include "Engine.hpp"
#include "Enemy.hpp"
#include "Player.hpp"
#include "Constants.hpp"
#include "Camera.hpp"
#include <SDL3/SDL.H>
#include <cmath>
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
      const int tileSize = GameConfig::TILE_SIZE;

      SDL_FRect projectedHitBox = entity->getColisionBox();
      projectedHitBox.x += dx;
      projectedHitBox.y += dy;
      
      int colMin = std::floor(projectedHitBox.x / tileSize);
      int colMax = std::floor((projectedHitBox.x + projectedHitBox.w - 0.001f) / tileSize);

      int rowMin = std::floor(projectedHitBox.y / tileSize);
      int rowMax = std::floor((projectedHitBox.y + projectedHitBox.h - 0.001f) / tileSize);
        
      auto fromTileToRect = [](int row, int col) -> SDL_FRect {
          const int tSize = GameConfig::TILE_SIZE;

          return {
              static_cast<float>(col * tSize),
              static_cast<float>(row * tSize),
              static_cast<float>(tSize),
              static_cast<float>(tSize)
          };
      };
      
      for (int row = rowMin; row <= rowMax; row++) {
        for (int col = colMin; col <= colMax; col++) {
          
          if (row < 0 || row >= GameConfig::MAP_HEIGHT || col < 0 || col >= GameConfig::MAP_WIDTH) continue;
            
          if (map[row][col] == 1 && goingToColideRect(projectedHitBox, fromTileToRect(row, col))) {
            return true;
            
          }
        }
      }
      
      return false;
  }

  Entity* Collision::isOnEntityRad(Enemy* enemy, float dx, float dy, const std::vector<Entity*>& entities) {
    Vec2 enemyPos = enemy->tc.worldPosition; 
    Vec2 center(enemyPos.x + dx, enemyPos.y + dy);
    
    for (const auto& entity : entities) {
      if (entity == enemy || !entity->isActive()) continue;
      
      Vec2 enPos = entity->getPosition();
      float d2=
        (enPos.x - center.x) * (enPos.x - center.x) +
        (enPos.y - center.y) * (enPos.y - center.y);
      float r2 = enemy->radius * enemy->radius;
      
      if (d2 <= r2) return entity;
              
    }
    return nullptr;

  }
}
