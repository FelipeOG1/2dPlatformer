
#pragma once

#include "Components.hpp"
#include "Vec2.hpp"

class Display;
class Camera;

class Entity {

    bool active;
    SDL_FRect collisionBox;

public:

    enum EntityType {
        T_PLAYER,
        T_ENEMY,
        T_BULLET
    } type;

    TransformComponent tc;
    MoveComponent mc;
    HealthComponent hc;
    VisualComponent vc;

    bool canTakeDamage;
    bool isHit = false;
    Vec2 spawnPosition;

    Entity(
        Vec2 spawnPosition,
        int w,
        int h,
        float speed,
        EntityType type,
        bool canTakeDamage,
        bool active
    );

    virtual ~Entity() = default;

    virtual void draw(Display& display, const Camera& camera) = 0;
    virtual void update(float deltatime) = 0;

    void takeDamage(float damage);

    Vec2& getPosition();
    const Vec2& getPosition() const;

    const bool isActive() const;
    void setActive(bool status);

    void setColor(SDL_Color color);
    SDL_Color getColor() const;

    void setPosition(Vec2 pos);

    SDL_FRect getColisionBox() const;
};

