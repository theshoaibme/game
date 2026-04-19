/**
 * @file Player.h
 * @brief Defines the Player class for managing the main character.
 */

#pragma once

#include "CustomMath.h"

/**
 * @class Player
 * @brief Represents the human-controlled character.
 */
class Player {
public:
    /** @brief Constructor. */
    Player();

    /** @brief Updates player physics and input handling. */
    void update(float dt, const bool* keyState);
    /** @brief Reduces player health. */
    void takeDamage(float amount);
    /** @brief Restores player health. */
    void heal(float amount);

    /** @return Current world position. */
    math::Vec3 getPosition() const { return position_; }
    /** @return Current velocity vector. */
    math::Vec3 getVelocity() const { return velocity_; }
    /** @brief Sets the player's world position. */
    void setPosition(const math::Vec3& p) { position_ = p; }
    /** @return Current health value. */
    float getHealth() const { return hp_; }
    /** @return Maximum possible health. */
    float getMaxHealth() const { return maxHP_; }
    /** @return true if the player is currently on the ground. */
    bool isOnGround() const { return onGround_; }

private:
    /** @brief Internal helper to handle movement input. */
    void applyMovement(float dt, const bool* keyState);
    /** @brief Internal helper to handle jump input. */
    void applyJump(const bool* keyState);

    math::Vec3 position_{0.0f, 0.0f, 0.0f}; /**< World position. */
    math::Vec3 velocity_{0.0f, 0.0f, 0.0f}; /**< Velocity vector. */

    float speed_ = 5.0f;      /**< Horizontal movement speed. */
    float jumpForce_ = 8.0f;  /**< Upward force applied on jump. */
    float gravity_ = -20.0f;  /**< Downward acceleration. */

    float maxHP_ = 100.0f;    /**< Maximum health pool. */
    float hp_ = 100.0f;       /**< Current health pool. */

    bool onGround_ = true;    /**< Physical state for movement logic. */
};
