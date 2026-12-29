#pragma once
#include "Entity.hpp"
class Display;
class Camera;
class Game;

class Bullet : public Entity {
    
    float bulletDamage;
    Game* gameContext;
    Entity* shooter; // who spawned the bullet
public:
    Vec2 direction;
    Bullet();   
    void draw(Display& display, const Camera& camera) override;
    void update(float deltatime) override;
    void shoot();
    void setGameContext(Game* context) { gameContext = context; };
    void setShooter(Entity* entity) { shooter = entity; };
};
