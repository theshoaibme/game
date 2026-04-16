#pragma once

#include "Types.h"
//bomb implementation
class Bomb {
public:
    Bomb(int ownerId, BombType type, const Vec2& position);

    void update(float dt);

    bool shouldExplode() const;
    bool isExpired() const;
    bool isExploded() const;

    void markExploded();
    void setExpired();

    int getOwnerId() const;
    BombType getType() const;
    const Vec2& getPosition() const;
    void setPosition(const Vec2& p);

    float getFuse() const;
    float getMaxFuse() const;
    float getRadius() const;
    float getDamage() const;

    bool isStickyAttached() const;
    void attachToEnemy(int enemyId);
    int getAttachedEnemyId() const;

    void attachToStatic();

    void setSmokeDuration(float v);
    float getSmokeDuration() const;

    void setFlashDuration(float v);
    float getFlashDuration() const;

private:
    void configureByType();

    int ownerId_;
    BombType type_;
    Vec2 position_;

    float fuse_ = 2.0f;
    float maxFuse_ = 2.0f;
    float radius_ = 1.8f;
    float damage_ = 22.0f;

    bool exploded_ = false;
    bool expired_ = false;

    bool stickyAttached_ = false;
    int attachedEnemyId_ = -1;

    float smokeDuration_ = 0.0f;
    float flashDuration_ = 0.0f;
};
