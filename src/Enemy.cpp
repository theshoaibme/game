/**
 * @file Enemy.cpp
 * @brief Implementation of the Enemy class and its behavior manager.
 */

#include "Enemy.h"

#include <algorithm>
#include <cmath>

#include "Combat.h"

/** @brief Default constructor. */
Enemy::Enemy() = default;

/** @brief Constructor with spawn position. */
Enemy::Enemy(const math::Vec3& spawnPos) : position_(spawnPos) {}

/**
 * @brief Main update loop for an enemy.
 * 
 * Determines state (Idle, Chase, Attack, Escape, Dead) and performs movement.
 */
void Enemy::update(float dt, const math::Vec3& playerPos) {
    if (currentState_ == EnemyState::DEAD) return;

    const math::Vec3 toPlayer = playerPos - position_;
    const float dist = math::Vec3::length(toPlayer);

    if (hp_ <= 0.0f) {
        currentState_ = EnemyState::DEAD;
        return;
    }

    if (hp_ < 20.0f) {
        currentState_ = EnemyState::ESCAPE;
    } else if (dist <= attackRange_) {
        currentState_ = EnemyState::ATTACK;
    } else if (dist <= detectionRange_) {
        currentState_ = EnemyState::CHASE;
    } else {
        currentState_ = EnemyState::IDLE;
    }

    switch (currentState_) {
        case EnemyState::IDLE:
            break;
        case EnemyState::CHASE: {
            math::Vec3 dir = (dist > 0.001f) ? math::Vec3::normalize(toPlayer) : math::Vec3(0.0f, 0.0f, 0.0f);
            position_.x += dir.x * speed_ * dt;
            position_.y += dir.y * speed_ * dt;
            position_.z += dir.z * speed_ * dt;
            break;
        }
        case EnemyState::ATTACK:
            attackCooldown_ -= dt;
            if (attackCooldown_ <= 0.0f) attackCooldown_ = 1.0f;
            break;
        case EnemyState::ESCAPE: {
            math::Vec3 away = (dist > 0.001f) ? math::Vec3::normalize(toPlayer) * -1.0f : math::Vec3(0.0f, 0.0f, 0.0f);
            position_.x += away.x * (speed_ * 1.3f) * dt;
            position_.y += away.y * (speed_ * 1.3f) * dt;
            position_.z += away.z * (speed_ * 1.3f) * dt;
            break;
        }
        case EnemyState::DEAD:
            break;
    }
}

/** @brief Inflicts damage on the enemy. */
void Enemy::takeDamage(float amount) {
    if (currentState_ == EnemyState::DEAD || amount <= 0.0f) return;
    hp_ -= amount;
    if (hp_ <= 0.0f) {
        hp_ = 0.0f;
        currentState_ = EnemyState::DEAD;
    }
}

/** @brief [Placeholder] Renders the enemy model. */
void Enemy::render() const {
    if (currentState_ == EnemyState::DEAD) return;
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

/** @brief Spawns a new wave of enemies in a circle around a center point. */
void EnemyManager::spawnWave(int count, const math::Vec3& arenaCenter) {
    enemies_.clear();
    enemies_.reserve(static_cast<size_t>(count));
    const float radius = 15.0f;
    for (int i = 0; i < count; ++i) {
        const float angle = 2.0f * M_PI * (static_cast<float>(i) / std::max(1, count));
        math::Vec3 pos = arenaCenter + math::Vec3(std::cos(angle) * radius, 0.0f, std::sin(angle) * radius);
        enemies_.emplace_back(pos);
    }
}

/** @brief Updates all active enemies in the collection. */
void EnemyManager::updateAll(float dt, const math::Vec3& playerPos) {
    for (Enemy& enemy : enemies_) enemy.update(dt, playerPos);
}

/** @brief Checks collisions between missiles and enemies, and prunes dead ones. */
void EnemyManager::checkAllCollisions(std::vector<Missile>& missiles) {
    for (Missile& missile : missiles) {
        if (!missile.active) continue;
        for (Enemy& enemy : enemies_) {
            if (enemy.isDead()) continue;
            if (math::Vec3::distance(enemy.getPosition(), missile.position) < 1.5f) {
                enemy.takeDamage(30.0f);
                missile.active = false;
                break;
            }
        }
    }
    enemies_.erase(std::remove_if(enemies_.begin(), enemies_.end(), [](const Enemy& e) { return e.isDead(); }), enemies_.end());
}
