/**
 * @file Player.cpp
 * @brief Implementation of the legacy Player class.
 */

#include "Player.h"

#include <algorithm>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

/** @brief Default constructor. */
Player::Player() = default;

/**
 * @brief Updates player physics and input handling.
 * 
 * @param dt Delta time.
 * @param keyState Pointer to the keyboard state array.
 */
void Player::update(float dt, const bool* keyState) {
    applyMovement(dt, keyState);
    applyJump(keyState);

    velocity_.y += gravity_ * dt;
    position_.x += velocity_.x * dt;
    position_.y += velocity_.y * dt;
    position_.z += velocity_.z * dt;

    if (position_.y <= 0.0f) {
        position_.y = 0.0f;
        velocity_.y = 0.0f;
        onGround_ = true;
    }
}

/** @brief Reduces player health. */
void Player::takeDamage(float amount) {
    if (amount <= 0.0f) return;
    hp_ = std::max(0.0f, hp_ - amount);
}

/** @brief Restores player health. */
void Player::heal(float amount) {
    if (amount <= 0.0f) return;
    hp_ = std::min(maxHP_, hp_ + amount);
}

/** @brief Processes movement keys and updates horizontal velocity. */
void Player::applyMovement(float dt, const bool* keyState) {
    (void)dt;
    math::Vec3 move(0.0f, 0.0f, 0.0f);

    // Using WASD keys (ASCII)
    if (keyState['w'] || keyState['W']) move.z -= 1.0f;
    if (keyState['s'] || keyState['S']) move.z += 1.0f;
    if (keyState['a'] || keyState['A']) move.x -= 1.0f;
    if (keyState['d'] || keyState['D']) move.x += 1.0f;

    if (math::Vec3::length(move) > 0.0f) {
        move = math::Vec3::normalize(move);
    }

    velocity_.x = move.x * speed_;
    velocity_.z = move.z * speed_;
}

/** @brief Checks for jump input and applies upward force if grounded. */
void Player::applyJump(const bool* keyState) {
    if ((keyState[' '] || keyState[GLUT_KEY_UP + 1000]) && onGround_) {
        velocity_.y = jumpForce_;
        onGround_ = false;
    }
}
