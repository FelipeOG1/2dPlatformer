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
    Player(Vec2 spawnPosition, Game* context) : 
        Entity(spawnPosition, PlayerConfig::w, PlayerConfig::h, 200.0f, T_PLAYER, true, true),
        gameContext(context),
        fireTimer(0.0f),
        state(State::IDLE),
        verticalVelocity(0.0f),
        gravity(1500.0f),
        jumpForce(-600.0f),
        fireRate(0.2f) {}
  
    bool isGrounded();
    void shoot();
    void jump();
    void jumpAnimation();
    bool canMove(float dx, float dy);
    void draw(Display& display, const Camera& camera) override;
    void update(float deltatime) override;
    
    
};
