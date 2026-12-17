#pragma message("PLAYER.CPP IS BEING RECOMPILED")
#include "Player.hpp"
#include "Camera.hpp"
#include "Display.hpp"
#include "Engine.hpp"
#include "Game.hpp"
#include "Bullet.hpp"
#include "Components.hpp"

Player::Player(Vec2 spawnPosition, Game* context)
    : Entity(spawnPosition, PlayerConfig::w, PlayerConfig::h, 200.0f, T_PLAYER, true, true),
    gameContext(context),
    fireTimer(0.0f),
    state(State::IDLE),
    verticalVelocity(0.0f),
    gravity(3.3f),
    jumpForce(600.0f),
    fireRate(0.3f)
{
    SDL_Log("PLAYER CONSTRUCTOR: %p", (void*)this);
    SDL_Log("gravity: %f", gravity);
    SDL_Log("jumpForce: %f", jumpForce);
}

bool Player::isGrounded() {
  return !canMove(0.0f, 1.0f);
}

bool Player::canMove(float dx, float dy) {
  return (
      !gameContext->goingToColide(this, dx, dy) &&
      !gameContext->goingToColideTile(this, dx, dy) 
      );
}
void Player::jump() {
  this->state = State::JUMP;
  this->verticalVelocity = this->jumpForce;
}

void Player::shoot() {
    if (fireTimer <= 0.0f) {
        Vec2 pos = getPosition();
        pos.x += tc.w;
        gameContext->spawnBullet(pos, this);
        fireTimer += fireRate;
    }
}
void Player::draw(Display& display, const Camera& camera) {
    if (!isActive()) return;
	Vec2 cameraPos = camera.getCameraPosition();
  auto rect = this->getColisionBox();
  
  rect.x -= cameraPos.x;
  rect.y -= cameraPos.y;

  
	display.drawRect(rect, this->vc.color);
}



void Player::update(float deltatime) {
    if (!isActive()) return;

    const bool* keystate = SDL_GetKeyboardState(NULL);

    if (fireTimer > 0.0f) {
        fireTimer -= deltatime;
    }

    const float movement = mc.speed * deltatime;
  
       
    this->verticalVelocity += gravity * deltatime;

      
    float dy = this->verticalVelocity * deltatime;
      
    if (canMove(0.0f, dy)) {
      this->tc.worldPosition.y += dy;
    } else {
      this->verticalVelocity = 0.0f;
    } 
    if (keystate[SDL_SCANCODE_W]) {
        float dx = 0.0f;
        float dy = -movement;

        if (canMove(dx, dy)) {
            tc.worldPosition.y += dy;
        }
    }

    if (keystate[SDL_SCANCODE_S]) {
        float dx = 0.0f;
        float dy = movement;

        if (canMove(dx, dy)) {
            tc.worldPosition.y += dy;
        }
    }

    if (keystate[SDL_SCANCODE_A]) {
        float dx = -movement;
        float dy = 0.0f;

        if (canMove(dx, dy)) {
            tc.worldPosition.x += dx;
        }
    }

    if (keystate[SDL_SCANCODE_D]) {
        float dx = movement;
        float dy = 0.0f;

        if (canMove(dx, dy)) {
            tc.worldPosition.x += dx;
        }
    }

    if (keystate[SDL_SCANCODE_P]) shoot();
    if (keystate[SDL_SCANCODE_SPACE]) {
        this->gravity += 300.f;
        SDL_Log("PLAYER CONSTRUCTOR: %p", (void*)this);
        SDL_Log("gravity: %f", gravity);
        SDL_Log("jumpForce: %f", jumpForce);

      jump();
    }
      
    
}
