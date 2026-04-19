/**
 * @file Enemy.h
 * @brief Defines the Enemy class and EnemyManager for handling NPC behavior.
 */

#pragma once

#include <vector>
#include "CustomMath.h"

struct Missile;

/** @enum EnemyState
 * @brief Behavioral states for an individual enemy entity.
 */
enum class EnemyState {
    IDLE,
    CHASE,
    ATTACK,
    ESCAPE,
    DEAD
};

/**
 * @class Enemy
 * @brief Represents an individual enemy NPC in the game world.
 */
class Enemy {
public:
    /** @brief Default constructor. */
    Enemy();
    /** @brief Constructor with initial spawn position. */
    explicit Enemy(const math::Vec3& spawnPos);

    /** @brief Updates the enemy behavior logic. */
    void update(float dt, const math::Vec3& playerPos);
    /** @brief Deals damage to the enemy. */
    void takeDamage(float amount);
    /** @brief Renders the enemy sprite. */
    void render() const;

    /** @return Current world position. */
    math::Vec3 getPosition() const { return position_; }
    /** @return Current health points. */
    float getHP() const { return hp_; }
    /** @return Movement speed. */
    float getSpeed() const { return speed_; }
    /** @return Maximum distance to trigger an attack. */
    float getAttackRange() const { return attackRange_; }
    /** @return Maximum distance to detect the player. */
    float getDetectionRange() const { return detectionRange_; }
    /** @return Current behavioral state. */
    EnemyState getState() const { return currentState_; }
    /** @return true if the enemy is dead. */
    bool isDead() const { return currentState_ == EnemyState::DEAD; }

private:
    math::Vec3 position_{0.0f, 0.0f, 0.0f}; /**< World position. */
    float hp_ = 80.0f;                       /**< Current health. */
    float speed_ = 3.0f;                    /**< Movement speed. */

    float attackRange_ = 5.0f;              /**< Attack trigger distance. */
    float detectionRange_ = 20.0f;          /**< Player detection distance. */

    EnemyState currentState_ = EnemyState::IDLE; /**< Current behavior state. */
    float attackCooldown_ = 0.0f;                /**< Timer until the next attack is allowed. */
};

/**
 * @class EnemyManager
 * @brief Handles spawning and updating a collection of enemies.
 */
class EnemyManager {
public:
    /** @brief Spawns a wave of enemies around a center point. */
    void spawnWave(int count, const math::Vec3& arenaCenter);
    /** @brief Updates all active enemies in the collection. */
    void updateAll(float dt, const math::Vec3& playerPos);
    /** @brief Checks collisions between missiles and all enemies. */
    void checkAllCollisions(std::vector<Missile>& missiles);

    /** @return Reference to the list of active enemies. */
    std::vector<Enemy>& enemies() { return enemies_; }
    /** @return Const reference to the list of active enemies. */
    const std::vector<Enemy>& enemies() const { return enemies_; }

private:
    std::vector<Enemy> enemies_; /**< Collection of active enemy entities. */
};
