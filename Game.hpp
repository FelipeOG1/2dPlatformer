#pragma once
#include "Constants.hpp"
#include <vector>
#include <array>
#include "Engine.hpp"
#include "Bullet.hpp"
#include "Enemy.hpp"
#include "Entity.hpp"
#include "Player.hpp"
#include "Display.hpp"
#include "Camera.hpp"
#include "Timer.hpp"
#include "Vec2.hpp"
#include "Constants.hpp"

class Game {

private:
    Display display;
    Timer timer;
    Camera camera;
    std::array<Bullet, GameConfig::MAX_NUM_BULLETS> bullets;
    std::array<Enemy, GameConfig::MAX_ENEMIES> enemies;
    void spawnEntityMiddleRow(Entity* entity, int xPos);
    
    int map[GameConfig::MAP_HEIGHT][GameConfig::MAP_WIDTH] = {
     { 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1 },
     { 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 }
    };
    void initEnemies(int nEnemies);
public:
    std::vector<Entity*> entities;
    Player player;
   //
    Game() :
        display("2D Platformer"),
        player({ GameConfig::MAP_WIDTH / 2 * GameConfig::TILE_SIZE, (GameConfig::MAP_HEIGHT / 2 * GameConfig::TILE_SIZE) - (GameConfig::TILE_SIZE + PlayerConfig::h)  }, this),
        timer() {
        entities.reserve(GameConfig::MAX_NUM_ENTITIES);
        entities.push_back(&player);
        for (Bullet& b : bullets) b.setGameContext(this);   
        initEnemies(1);
    }

    
    void start();
    std::vector<Entity*>& getEntities() { return entities; }
    void spawnBullet(Vec2 pos, Entity* shooter, Vec2 direction);
    Entity* goingToColide(Entity* entity, float dx, float dy);
    bool goingToColideTile(Entity* entity, float dx, float dy);
    void tDamage(Entity* inflictor, Entity* attacker, float damage); //quake inspired
    void drawEntities();
    void updateEntities(float deltatime);
    void drawMap();
    bool reachedEndMap(Entity* entity, float dx, float dy);
    void loadPlayerSprites();
    std::pair<int, int> getTilePosition(Entity* entity);
};
