#pragma once
#include "Vec2.hpp"
#include "Entity.hpp"
#include <SDL3/SDL.h>
#include "Components.hpp"
#include "Colors.hpp"

class Game;

class Enemy : public Entity {
  float animationTimer = 0.0f;
  SDL_Color defaultColor = Colors::PINK;
  bool canMove(float dx, float dy);
  bool isGrounded();

  void updateAI(float deltatime);
  
public:
  
    Game* gameContext;
    Enemy();    
    Enemy(Vec2 spawnPosition, Game* gameContext);
    void draw(Display& display, const Camera& camera) override;
    void update(float deltatime) override;   
    void startHitAnimation(float deltatime);
       
};
