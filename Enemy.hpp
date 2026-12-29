#pragma once
#include "Vec2.hpp"
#include "Entity.hpp"
#include <SDL3/SDL.h>
#include "Components.hpp"
#include "Colors.hpp"
class Entity;

enum class AIState {
  PATROL,
  ATTACK
};

enum class Direction {
  RIGHT,
  LEFT
};

class Game;
class Enemy : public Entity {
  float animationTimer = 0.0f;
  SDL_Color defaultColor = Colors::PINK;
  bool canMove(float dx, float dy);
  bool isGrounded();
  void updateAI(float deltatime);
  void patrol(float deltatime);
  void attack(float deltatime);
  Entity* otherIsOnRadius(float dx, float dy);
public:
    float fireTimer;
    float fireRate;
    Direction direction;
    AIState state;
    Game* gameContext;
    float radius;
    Enemy();    
    Enemy(Vec2 spawnPosition, Game* gameContext);
    void draw(Display& display, const Camera& camera) override;
    void update(float deltatime) override;  
    void shoot();
    void startHitAnimation(float deltatime);
       
};
