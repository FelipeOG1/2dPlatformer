
#include "Entity.hpp"

Entity::Entity(
    Vec2 spawnPosition,
    int w,
    int h,
    float speed,
    EntityType type,
    bool canTakeDamage,
    bool active
)
    : canTakeDamage(canTakeDamage),
    active(active),
    tc{ spawnPosition, w, h },
    mc{ speed },
    vc{ Colors::PINK },
    spawnPosition(spawnPosition),
    type(type) {
}

void Entity::takeDamage(float damage) {
    hc.health -= damage;
}

Vec2& Entity::getPosition() {
    return tc.worldPosition;
}

const Vec2& Entity::getPosition() const {
    return tc.worldPosition;
}

const bool Entity::isActive() const {
    return active;
}

void Entity::setActive(bool status) {
    active = status;
}

void Entity::setColor(SDL_Color color) {
    vc.color = color;
}

SDL_Color Entity::getColor() const {
    return vc.color;
}

void Entity::setPosition(Vec2 pos) {
    tc.worldPosition = pos;
}

SDL_FRect Entity::getColisionBox() const {
    return {
        tc.worldPosition.x,
        tc.worldPosition.y,
        static_cast<float>(tc.w),
        static_cast<float>(tc.h)
    };
}
