#pragma once
#include <vector>
#include "Constants.hpp"
#include <SDL3/SDL.h>
class Enemy;
class Camera;
class Player;
class Entity;
	namespace Engine {
    std::pair<int, int> getTilePosition(Entity* entity);
	
	
	namespace Collision {
		bool goingToColideRect(const SDL_FRect& rect1, const SDL_FRect& rect2);
		Entity* goingToColide(Entity* entity, float dx, float dy, const std::vector<Entity*>& entities);
		bool colidingWithTile(Entity* entity, float dx, float dy, int map[GameConfig::MAP_HEIGHT][GameConfig::MAP_WIDTH]);
    Entity* isOnEntityRad(Enemy* enemy, float dx, float dy, const std::vector<Entity*>& entities);
	};
}
	
