#include "Game.hpp"
#include "Vec2.hpp"
#include "Colors.hpp"
#include "Constants.hpp"
#include <math.h>
#include <string>
#include <cassert>
#include "Sprite.hpp"
//testing effectsd


void Game::loadPlayerSprites(float deltatime) {
  Sprite idleSprite("assets/player_blue_idle-sheet.png", display.get_render(), 3);
  assert(idleSprite.texture);
  Vec2 cameraPos = camera.getCameraPosition();
  
  
  SDL_FRect dst{
    player.tc.worldPosition.x
        + (player.tc.w - RENDER_WIDTH) / 2.0f
        - cameraPos.x,

    player.tc.worldPosition.y
        + player.tc.h
        - RENDER_HEIGHT
        - cameraPos.y
        + SPRITEOFFSET,

    RENDER_WIDTH,
    RENDER_HEIGHT
  };
  
  SDL_FRect src = {
      FRAME_WIDTH,    // X in spritesheet
      0.0f,    // Y in spritesheet
      128.0f,  // Frame width
      160.0f   // Frame height
  };
  
  SDL_RenderTexture(display.get_render(), idleSprite.texture, &src, &dst);
}
void Game::drawMap() {
    for (int row = 0; row < GameConfig::MAP_HEIGHT; row++) {
        for (int col = 0; col < GameConfig::MAP_WIDTH; col++) {
            SDL_FRect tileRect = {
				   static_cast<float>(col * GameConfig::TILE_SIZE - camera.getCameraPosition().x),
				   static_cast<float>(row * GameConfig::TILE_SIZE - camera.getCameraPosition().y),
				   static_cast<float>(GameConfig::TILE_SIZE),
				   static_cast<float>(GameConfig::TILE_SIZE),
				};
               auto color = map[row][col] == 0 ? Colors::BLACK : Colors::GREEN;
               display.drawRect(tileRect, color);
             
        }
    }
}

void Game::spawnEntityMiddleRow(Entity *entity, int xPos) {
  auto yPos = static_cast<float>(GameConfig::MAP_HEIGHT / 2 * GameConfig::TILE_SIZE - (GameConfig::TILE_SIZE + entity->tc.h));
  xPos = static_cast<float>(xPos);
  Vec2 spawnPosition(xPos, yPos);
  entity->spawnPosition = spawnPosition;
  entity->setPosition(spawnPosition);
  entity->setActive(true);
  
  entities.push_back(entity);
}

void Game::initEnemies(int nEnemies) {
  int xPos = GameConfig::TILE_SIZE + PlayerConfig::w + 100;
  for (int i{0}; i < std::min(nEnemies, GameConfig::MAX_ENEMIES); i++, xPos += xPos) {
    enemies[i].gameContext = this;
    spawnEntityMiddleRow(&enemies[i], xPos);
  }
}

std::pair<int, int> Game::getTilePosition(Entity* entity) {
    int row = static_cast<int>(entity->tc.worldPosition.y) / GameConfig::TILE_SIZE;
    int col = static_cast<int>(entity->tc.worldPosition.x) / GameConfig::TILE_SIZE;
    return { row, col };
    
}

void Game::tDamage(Entity* inflictor, Entity* attacker, float damage) {
    inflictor->takeDamage(damage);
    inflictor->isHit = true; 
    if (inflictor->hc.health <= 0.0f) inflictor->setActive(false);
}

void Game::spawnBullet(Vec2 pos, Entity* shooter, Vec2 direction) {
    for (Bullet& bullet : bullets) {
        if (!bullet.isActive()) {
            bullet.setActive(true);
            bullet.tc.worldPosition = pos;
            bullet.setShooter(shooter);
            bullet.direction = direction;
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
        if (bullet.isActive()) bullet.update(deltatime);
    } 
}



void Game::start() {
    bool isRunning = true;
    SDL_Event event;
    loadPlayerSprites();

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
        Enemy e1 = enemies[0];
        
        display.showDebugText({
          {"Enemy X", std::to_string(e1.tc.worldPosition.x)},
          {"Spawn x", std::to_string(e1.spawnPosition.x)},
          {"player y", std::to_string(player.tc.worldPosition.y)},
          
      });
        
        loadPlayerSprites(deltatime);
        display.renderCircle({e1.tc.worldPosition.x - camera.getCameraPosition().x, e1.tc.worldPosition.y - camera.getCameraPosition().y}, e1.radius, Colors::RED);
        display.present();
    }
}
