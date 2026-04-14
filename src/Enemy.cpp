#include "Enemy.h"

#include <algorithm>

#include <glm/geometric.hpp>
#include <glm/gtc/constants.hpp>

#include "Combat.h"

Enemy::Enemy() = default;

Enemy::Enemy(const glm::vec3& spawnPos) : position_(spawnPos) {}

void Enemy::update(float dt, const glm::vec3& playerPos) {
    if (currentState_ == EnemyState::DEAD) {
        return;
    }

    const glm::vec3 toPlayer = playerPos - position_;
    const float dist = glm::length(toPlayer);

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
            glm::vec3 dir = (dist > 0.001f) ? glm::normalize(toPlayer) : glm::vec3(0.0f);
            position_ += dir * speed_ * dt;
            break;
        }
        case EnemyState::ATTACK:
            attackCooldown_ -= dt;
            if (attackCooldown_ <= 0.0f) {
                attackCooldown_ = 1.0f;
            }
            break;
        case EnemyState::ESCAPE: {
            glm::vec3 away = (dist > 0.001f) ? -glm::normalize(toPlayer) : glm::vec3(0.0f);
            position_ += away * (speed_ * 1.3f) * dt;
            break;
        }
        case EnemyState::DEAD:
            break;
    }
}

void Enemy::takeDamage(float amount) {
    if (currentState_ == EnemyState::DEAD || amount <= 0.0f) {
        return;
    }

    hp_ -= amount;
    if (hp_ <= 0.0f) {
        hp_ = 0.0f;
        currentState_ = EnemyState::DEAD;
    }
}

void Enemy::render() const {
    // Rendering is handled externally by Game::renderCharacter() so that
    // both the player and each enemy share the exact same stick-figure body.
}

void EnemyManager::spawnWave(int count, const glm::vec3& arenaCenter) {
    enemies_.clear();
    enemies_.reserve(static_cast<size_t>(count));

    const float radius = 15.0f;
    for (int i = 0; i < count; ++i) {
        const float angle = glm::two_pi<float>() * (static_cast<float>(i) / std::max(1, count));
        glm::vec3 pos = arenaCenter + glm::vec3(std::cos(angle) * radius, 0.0f, std::sin(angle) * radius);
        enemies_.emplace_back(pos);
    }
}

void EnemyManager::updateAll(float dt, const glm::vec3& playerPos) {
    for (Enemy& enemy : enemies_) {
        enemy.update(dt, playerPos);
    }
}

void EnemyManager::checkAllCollisions(std::vector<Missile>& missiles) {
    for (Missile& missile : missiles) {
        if (!missile.active) {
            continue;
        }

        for (Enemy& enemy : enemies_) {
            if (enemy.isDead()) {
                continue;
            }

            if (glm::distance(enemy.getPosition(), missile.position) < 1.5f) {
                enemy.takeDamage(30.0f);
                missile.active = false;
                break;
            }
        }
    }

    enemies_.erase(
        std::remove_if(enemies_.begin(), enemies_.end(), [](const Enemy& e) { return e.isDead(); }),
        enemies_.end());
}
