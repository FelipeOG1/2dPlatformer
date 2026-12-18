#include "Enemy.hpp"
#include "Camera.hpp"
#include "Display.hpp"
#include "Entity.hpp"
#include "Vec2.hpp"
#include "Colors.hpp"
#include <SDL3/SDL.h>
#include "Game.hpp"
#include "Engine.hpp"
Enemy::Enemy() : 
  Entity({0.0f, 0.0f}, 32, 60, 200.0f, T_ENEMY, true, false),
  state(AIState::PATROL),
  radius(100.0f),
  direction(Direction::RIGHT){};

Enemy::Enemy(Vec2 spawnPosition, Game* gameContext) :
  Entity(spawnPosition, 100, 100, 200.0f, T_ENEMY, true, false),
  gameContext(gameContext) {};



Entity* Enemy::otherIsOnRadius(float dx, float dy) {
  auto other = Engine::Collision::isOnEntityRad(this, dx, dy, this->gameContext->entities);
  return other;
}

bool Enemy::canMove(float dx, float dy) {
  
  return (!gameContext->goingToColideTile(this, dx, dy) &&
          !gameContext->goingToColide(this, dx, dy)); 
         
}

bool Enemy::isGrounded() {
  return !canMove(0.0f, 1.0f);
}
void Enemy::draw(Display& display, const Camera& camera) {
	if (!isActive()) return;
  
	Vec2 cameraPos = camera.getCameraPosition();
  SDL_FRect rect = this->getColisionBox();
  rect.x -= cameraPos.x;
  rect.y -= cameraPos.y;
	
	display.drawRect(rect, vc.color);
}

void Enemy::startHitAnimation(float deltatime) {
  setColor(Colors::RED);
  animationTimer += deltatime;
  if (animationTimer > 0.14f) {
    isHit = false;
    animationTimer = 0.0f;
    setColor(defaultColor);
  }
}


void Enemy::patrol(float deltatime) {
  float mov = this->mc.speed * deltatime;
  float maxRight = 200.0f;
  bool hitRightGoal = this->tc.worldPosition.x - this->spawnPosition.x >= maxRight;
  bool isOnSpawnPosition = this->tc.worldPosition.x <= this->spawnPosition.x;
  
  switch (this->direction) {
    case Direction::RIGHT:
      if (canMove(mov, 0.0f)) this->tc.worldPosition.x += mov;  
      if (hitRightGoal) this->direction = Direction::LEFT;
      break;
      
    case Direction::LEFT:
      mov = -mov;
      if (canMove(-mov, 0.0f)) this->tc.worldPosition.x += mov;
      if (isOnSpawnPosition) this->direction = Direction::RIGHT;
      break;
  }
  
  Entity* onRadius = otherIsOnRadius(mov,0.0f);
  if (onRadius == &this->gameContext->player) {
    SDL_Log("Player is on!!");
    
  }
  //if (otherIsOnRadius(mov, 0.0f)) this->tc.worldPosition.y -= mov;
  
}

void Enemy::updateAI(float deltatime) {
  switch(this->state) {
    case AIState::PATROL:
      patrol(deltatime);
    
    case AIState::ATTACK:
      
      break;
      
    
      
  };
  
}

void Enemy::update(float deltatime) {
  if (!isActive()) return;
  
  updateAI(deltatime);
  
  if (isHit) {
    startHitAnimation(deltatime);
  }
    
}
