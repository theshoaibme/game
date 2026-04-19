/**
 * @file Bomb.cpp
 * @brief Implementation of the Bomb class for explosive projectiles.
 */

#include "Bomb.h"

#include <algorithm>

/**
 * @brief Constructor for a new bomb.
 */
Bomb::Bomb(int ownerId, BombType type, const Vec2& position)
    : ownerId_(ownerId), type_(type), position_(position) {
    configureByType();
}

/**
 * @brief Updates the bomb's fuse timer.
 */
void Bomb::update(float dt) {
    if (exploded_ || expired_) {
        return;
    }

    fuse_ = std::max(0.0f, fuse_ - dt);
}

/** @return true if the fuse has reached zero. */
bool Bomb::shouldExplode() const {
    return !exploded_ && !expired_ && fuse_ <= 0.0f;
}

/** @return true if the bomb has expired without exploding. */
bool Bomb::isExpired() const { return expired_; }
/** @return true if the bomb has already exploded. */
bool Bomb::isExploded() const { return exploded_; }

/** @brief Marks the bomb as having exploded. */
void Bomb::markExploded() { exploded_ = true; }
/** @brief Marks the bomb as expired. */
void Bomb::setExpired() { expired_ = true; }

/** @return The ID of the entity that threw the bomb. */
int Bomb::getOwnerId() const { return ownerId_; }
/** @return The functional type of the bomb. */
BombType Bomb::getType() const { return type_; }
/** @return Current 2D position in the world. */
const Vec2& Bomb::getPosition() const { return position_; }
/** @brief Sets the 2D position of the bomb. */
void Bomb::setPosition(const Vec2& p) { position_ = p; }

/** @return Current fuse time remaining. */
float Bomb::getFuse() const { return fuse_; }
/** @return The initial fuse duration. */
float Bomb::getMaxFuse() const { return maxFuse_; }
/** @return The radius of the explosion effect. */
float Bomb::getRadius() const { return radius_; }
/** @return Damage dealt by the explosion. */
float Bomb::getDamage() const { return damage_; }

/** @return true if the bomb is currently attached to an entity or surface. */
bool Bomb::isStickyAttached() const { return stickyAttached_; }

/** @brief Attaches the bomb to a specific enemy entity. */
void Bomb::attachToEnemy(int enemyId) {
    stickyAttached_ = true;
    attachedEnemyId_ = enemyId;
}

/** @return The ID of the entity the bomb is attached to. */
int Bomb::getAttachedEnemyId() const { return attachedEnemyId_; }

/** @brief Attaches the bomb to the static world geometry. */
void Bomb::attachToStatic() {
    stickyAttached_ = true;
    attachedEnemyId_ = -1;
}

/** @brief Sets the duration for smoke effects (for Smoke bombs). */
void Bomb::setSmokeDuration(float v) { smokeDuration_ = v; }
/** @return Duration of smoke effects. */
float Bomb::getSmokeDuration() const { return smokeDuration_; }

/** @brief Sets the duration for flashbang effects (for Flash bombs). */
void Bomb::setFlashDuration(float v) { flashDuration_ = v; }
/** @return Duration of flash effects. */
float Bomb::getFlashDuration() const { return flashDuration_; }

/**
 * @brief Configures internal properties (fuse, radius, damage) based on the BombType.
 */
void Bomb::configureByType() {
    switch (type_) {
        case BombType::Normal:
            maxFuse_ = fuse_ = 1.6f;
            radius_ = 1.8f;
            damage_ = 24.0f;
            break;
        case BombType::Cluster:
            maxFuse_ = fuse_ = 1.9f;
            radius_ = 2.0f;
            damage_ = 18.0f;
            break;
        case BombType::Timer:
            maxFuse_ = fuse_ = 4.0f;
            radius_ = 2.2f;
            damage_ = 30.0f;
            break;
        case BombType::Sticky:
            maxFuse_ = fuse_ = 2.7f;
            radius_ = 1.7f;
            damage_ = 28.0f;
            break;
        case BombType::Smoke:
            maxFuse_ = fuse_ = 1.3f;
            radius_ = 3.0f;
            damage_ = 0.0f;
            smokeDuration_ = 4.0f;
            break;
        case BombType::Flash:
            maxFuse_ = fuse_ = 1.2f;
            radius_ = 2.5f;
            damage_ = 6.0f;
            flashDuration_ = 2.2f;
            break;
        case BombType::ClusterMini:
            maxFuse_ = fuse_ = 0.45f;
            radius_ = 1.2f;
            damage_ = 12.0f;
            break;
    }
}
