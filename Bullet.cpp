#include "Bullet.hpp"
#include "Camera.hpp"
#include "Display.hpp"
#include <SDL3/SDL.H>
#include "Vec2.hpp"
#include "Colors.hpp"
#include "Game.hpp"
#include  <iostream>

void Bullet::draw(Display& display, const Camera& camera) {
	if (!isActive()) return;
  Vec2 cameraPos = camera.getCameraPosition();
  auto rect = this->getColisionBox();
  rect.x -= cameraPos.x;
  rect.y -= cameraPos.y;

	display.drawRect(rect, Colors::GREEN);
}

void Bullet::update(float deltatime) {
  if (!isActive()) return;
	
  float dx = mc.speed * deltatime;
	
  Entity* colidingWith = gameContext->goingToColide(this, dx, 0.0f);

  if (gameContext->goingToColideTile(this, dx, 0.0f)) {
    setActive(false);
  }
	
	if (colidingWith && colidingWith->type == T_ENEMY) {
		setActive(false);
	if (colidingWith->canTakeDamage) {
			gameContext->tDamage(colidingWith, shooter, bulletDamage);
		}
	}
	tc.worldPosition.x += dx;
}
