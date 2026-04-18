#pragma once

#include "CustomMath.h"

class Player {
public:
    Player();

    void update(float dt, const bool* keyState);
    void takeDamage(float amount);
    void heal(float amount);

    math::Vec3 getPosition() const { return position_; }
    math::Vec3 getVelocity() const { return velocity_; }
    void setPosition(const math::Vec3& p) { position_ = p; }
    float getHealth() const { return hp_; }
    float getMaxHealth() const { return maxHP_; }
    bool isOnGround() const { return onGround_; }

private:
    void applyMovement(float dt, const bool* keyState);
    void applyJump(const bool* keyState);

    math::Vec3 position_{0.0f, 0.0f, 0.0f};
    math::Vec3 velocity_{0.0f, 0.0f, 0.0f};

    float speed_ = 5.0f;
    float jumpForce_ = 8.0f;
    float gravity_ = -20.0f;

    float maxHP_ = 100.0f;
    float hp_ = 100.0f;

    bool onGround_ = true;
};
