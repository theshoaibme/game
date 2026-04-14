#include "Player.h"

#include <algorithm>

#include <GLFW/glfw3.h>
#include <glm/geometric.hpp>

Player::Player() = default;

void Player::update(float dt, const bool* keyState) {
    applyMovement(dt, keyState);
    applyJump(keyState);

    velocity_.y += gravity_ * dt;
    position_ += velocity_ * dt;

    if (position_.y <= 0.0f) {
        position_.y = 0.0f;
        velocity_.y = 0.0f;
        onGround_ = true;
    }
}

void Player::takeDamage(float amount) {
    if (amount <= 0.0f) {
        return;
    }
    hp_ = std::max(0.0f, hp_ - amount);
}

void Player::heal(float amount) {
    if (amount <= 0.0f) {
        return;
    }
    hp_ = std::min(maxHP_, hp_ + amount);
}

void Player::applyMovement(float dt, const bool* keyState) {
    (void)dt;
    glm::vec3 move(0.0f);

    if (keyState[GLFW_KEY_W]) {
        move.z -= 1.0f;
    }
    if (keyState[GLFW_KEY_S]) {
        move.z += 1.0f;
    }
    if (keyState[GLFW_KEY_A]) {
        move.x -= 1.0f;
    }
    if (keyState[GLFW_KEY_D]) {
        move.x += 1.0f;
    }

    if (glm::length(move) > 0.0f) {
        move = glm::normalize(move);
    }

    velocity_.x = move.x * speed_;
    velocity_.z = move.z * speed_;
}

void Player::applyJump(const bool* keyState) {
    if (keyState[GLFW_KEY_SPACE] && onGround_) {
        velocity_.y = jumpForce_;
        onGround_ = false;
    }
}
