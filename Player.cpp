#include "Player.hpp"
#include "Camera.hpp"
#include "Display.hpp"
#include "Colors.hpp"
#include "Engine.hpp"
#include <array>
#include "Constants.hpp"
#include "Game.hpp"
#include "Bullet.hpp"
#include "Components.hpp"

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
	SDL_FRect rect = {
		this->tc.worldPosition.x - cameraPos.x,
		this->tc.worldPosition.y - cameraPos.y,
		this->tc.w,
		this->tc.h
	};
	
	display.drawRect(rect, vc.color);
}

void Player::update(float deltatime) {
    if (!isActive()) return;

    const bool* keystate = SDL_GetKeyboardState(NULL);
    gameContext->goingToColideTile(this, 0.0f, 0.0f);

    if (fireTimer > 0.0f) {
        fireTimer -= deltatime;
    }

    const float movement = mc.speed * deltatime;

    if (keystate[SDL_SCANCODE_W]) {
        float dx = 0.0f;
        float dy = -movement;

        if (!gameContext->goingToColide(this, dx, dy) &&
            !gameContext->reachedEndMap(this, dx, dy)) {
            tc.worldPosition.y += dy;
        }
    }

    if (keystate[SDL_SCANCODE_S]) {
        float dx = 0.0f;
        float dy = movement;

        if (!gameContext->goingToColide(this, dx, dy) &&
            !gameContext->reachedEndMap(this, dx, dy)) {
            tc.worldPosition.y += dy;
        }
    }

    if (keystate[SDL_SCANCODE_A]) {
        float dx = -movement;
        float dy = 0.0f;

        if (!gameContext->goingToColide(this, dx, dy) &&
            !gameContext->reachedEndMap(this, dx, dy)) {
            tc.worldPosition.x += dx;
        }
    }

    if (keystate[SDL_SCANCODE_D]) {
        float dx = movement;
        float dy = 0.0f;

        if (!gameContext->goingToColide(this, dx, dy) &&
            !gameContext->reachedEndMap(this, dx, dy)) {
            tc.worldPosition.x += dx;
        }
    }
    if (keystate[SDL_SCANCODE_P]) {
        shoot();

    }

}
       

