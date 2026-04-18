#pragma once

#include <vector>
#include "CustomMath.h"

struct Missile;

enum class EnemyState {
    IDLE,
    CHASE,
    ATTACK,
    ESCAPE,
    DEAD
};

class Enemy {
public:
    Enemy();
    explicit Enemy(const math::Vec3& spawnPos);

    void update(float dt, const math::Vec3& playerPos);
    void takeDamage(float amount);
    void render() const;

    math::Vec3 getPosition() const { return position_; }
    float getHP() const { return hp_; }
    float getSpeed() const { return speed_; }
    float getAttackRange() const { return attackRange_; }
    float getDetectionRange() const { return detectionRange_; }
    EnemyState getState() const { return currentState_; }
    bool isDead() const { return currentState_ == EnemyState::DEAD; }

private:
    math::Vec3 position_{0.0f, 0.0f, 0.0f};
    float hp_ = 80.0f;
    float speed_ = 3.0f;

    float attackRange_ = 5.0f;
    float detectionRange_ = 20.0f;

    EnemyState currentState_ = EnemyState::IDLE;
    float attackCooldown_ = 0.0f;
};

class EnemyManager {
public:
    void spawnWave(int count, const math::Vec3& arenaCenter);
    void updateAll(float dt, const math::Vec3& playerPos);
    void checkAllCollisions(std::vector<Missile>& missiles);

    std::vector<Enemy>& enemies() { return enemies_; }
    const std::vector<Enemy>& enemies() const { return enemies_; }

private:
    std::vector<Enemy> enemies_;
};
