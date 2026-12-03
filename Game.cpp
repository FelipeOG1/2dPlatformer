#include "Game.hpp"
#include "Vec2.hpp"
#include "Colors.hpp"
#include <iostream>
#include "Constants.hpp"
#include <math.h>
//testing effectsd


bool Game::reachedEndMap(Entity* entity, float dx, float dy) {
    // checkd if any of player corners or sides colide with map end
    Vec2 entityPos = entity->getPosition();
    return (
        entityPos.x + dx < 0 ||
        entityPos.y + dy < 0 ||
        entityPos.x + dx + entity->tc.w > GameConfig::WORLD_WIDTH ||
        entityPos.y + dy + entity->tc.h > GameConfig::WORLD_HEIGHT 
        );

}
void Game::drawMap() {
    for (int row = 0; row < GameConfig::MAP_HEIGHT; row++) {
        for (int col = 0; col < GameConfig::MAP_WIDTH; col++) {
            //tile pos : row * tile size col tile * size
                SDL_FRect tileRect = {
               static_cast<float>(col * GameConfig::TILE_SIZE - camera.getCameraPosition().x),
               static_cast<float>(row * GameConfig::TILE_SIZE - camera.getCameraPosition().y),
               static_cast<float>(GameConfig::TILE_SIZE),
               static_cast<float>(GameConfig::TILE_SIZE),
                };
                display.drawRect(tileRect, Colors::BLUE);
            
        }
    }
}

void Game::initEnemies(int nEnemies) {
  float yPos{400.0f}, xPos{400.0f};
  for (int i=0; i < std::min(nEnemies, GameConfig::MAX_ENEMIES); ++i, yPos+=200) {
    Enemy& currEnemy = enemies[i];
    currEnemy.setPosition({xPos, yPos}); currEnemy.setActive(true);
    entities.push_back(&currEnemy);
  }
}

std::pair<int, int> Game::getTilePosition(Entity* entity) {
    int row = static_cast<int>(entity->tc.worldPosition.y) / GameConfig::TILE_SIZE;
    int col = static_cast<int>(entity->tc.worldPosition.x) / GameConfig::TILE_SIZE;
    return { row, col };
    
}

void Game::tDamage(Entity* inflictor, Entity* attacker, float damage) {
    inflictor->takeDamage(damage);
    inflictor->tc.worldPosition.x += 20.0;
    inflictor->isHit = true;
    if (inflictor->hc.health <= 0.0f) {
        inflictor->setActive(false);
    }
}

void Game::spawnBullet(Vec2 pos, Entity* shooter) {
    for (Bullet& bullet : bullets) {
        if (!bullet.isActive()) {
            bullet.setActive(true);
            bullet.tc.worldPosition = pos;
            bullet.setShooter(shooter);
            break;
        }
    }
}

Entity* Game::goingToColide(Entity* entity, float dx, float dy) {
    return Engine::Collision::goingToColide(entity, dx, dy, entities);   
}

bool Game::goingToColideTile(Entity* entity, float dx, float dy) {
    return Engine::Collision::colidingWithTile(entity, dx, dy, map);   
}


void Game::drawEntities() {
    for (auto& entity : entities) entity->draw(display, camera);
    for (Bullet& bullet : bullets) {
        bullet.draw(display, camera);
    }
}

void Game::updateEntities(float deltatime) {
    for (auto& entity : entities) entity->update(deltatime);
    for (Bullet& bullet : bullets) {
        bullet.update(deltatime);
    } 
}
void Game::start() {
    bool isRunning = true;
    SDL_Event event;

    while (isRunning) {
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_EVENT_QUIT:
                isRunning = false;
                break;
            }
        }

        float deltatime = timer.getDeltaTime();
        updateEntities(deltatime);
        camera.followTarget(player, display);

        display.clear();
        drawMap();
        drawEntities();
        display.present();
    }
}
