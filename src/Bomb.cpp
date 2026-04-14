#include "Bomb.h"

#include <algorithm>

Bomb::Bomb(int ownerId, BombType type, const Vec2& position)
    : ownerId_(ownerId), type_(type), position_(position) {
    configureByType();
}

void Bomb::update(float dt) {
    if (exploded_ || expired_) {
        return;
    }

    fuse_ = std::max(0.0f, fuse_ - dt);
}

bool Bomb::shouldExplode() const {
    return !exploded_ && !expired_ && fuse_ <= 0.0f;
}

bool Bomb::isExpired() const { return expired_; }
bool Bomb::isExploded() const { return exploded_; }

void Bomb::markExploded() { exploded_ = true; }
void Bomb::setExpired() { expired_ = true; }

int Bomb::getOwnerId() const { return ownerId_; }
BombType Bomb::getType() const { return type_; }
const Vec2& Bomb::getPosition() const { return position_; }
void Bomb::setPosition(const Vec2& p) { position_ = p; }

float Bomb::getFuse() const { return fuse_; }
float Bomb::getMaxFuse() const { return maxFuse_; }
float Bomb::getRadius() const { return radius_; }
float Bomb::getDamage() const { return damage_; }

bool Bomb::isStickyAttached() const { return stickyAttached_; }

void Bomb::attachToEnemy(int enemyId) {
    stickyAttached_ = true;
    attachedEnemyId_ = enemyId;
}

int Bomb::getAttachedEnemyId() const { return attachedEnemyId_; }

void Bomb::attachToStatic() {
    stickyAttached_ = true;
    attachedEnemyId_ = -1;
}

void Bomb::setSmokeDuration(float v) { smokeDuration_ = v; }
float Bomb::getSmokeDuration() const { return smokeDuration_; }

void Bomb::setFlashDuration(float v) { flashDuration_ = v; }
float Bomb::getFlashDuration() const { return flashDuration_; }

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
