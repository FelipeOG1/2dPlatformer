#pragma once

#include <SDL3/SDL.h>
#include "Vec2.hpp"
#include "Entity.hpp"
#include "Constants.hpp"
#include "Components.hpp"

class Display;
class Camera;
class Bullet;
class Game;
class Weapon;
class Rifle;


enum class State {
  IDLE,
  JUMP
};

class Player : public Entity {
private:
    Game* gameContext;
    float fireTimer;
    float fireRate;
public:
    State state;
    float verticalVelocity;
    float gravity;
    float jumpForce;
    
    Player(Vec2 spawnPosition, Game* context);
        
    bool isGrounded();
    void shoot(float deltatime);
    void jump();
    void jumpAnimation();
    bool canMove(float dx, float dy);
    void draw(Display& display, const Camera& camera) override;
    void update(float deltatime) override;
    
    
};
