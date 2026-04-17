#pragma once

#include <string>
#include <vector>
#include "CustomMath.h"

struct TransformComponent {
    math::Vec3 position = {0.0f, 0.0f, 0.0f};
    math::Vec3 scale = {1.0f, 1.0f, 1.0f};
    math::Vec3 rotation = {0.0f, 0.0f, 0.0f}; // Euler angles
};

struct SpriteComponent {
    std::string textureName;
    float color[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float uvRect[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    bool flipX = false;
};

struct VelocityComponent {
    math::Vec3 velocity = {0.0f, 0.0f, 0.0f};
    bool isGrounded = false;
};

enum class AttackType { Kick, Punch, Knife, Gun };

struct CombatComponent {
  bool isAttacking = false;
  float attackTimer = 0.0f;
  float attackDuration = 0.5f;
  float damage = 15.0f;
  AttackType activeAttack = AttackType::Kick;
};

struct SkeletonComponent {
    struct Bone {
        int parent = -1;
        math::Vec3 offset = {0.0f, 0.0f, 0.0f};
        math::Vec3 rotation = {0.0f, 0.0f, 0.0f};
        float length = 1.0f;
        math::Vec3 worldPos;
        math::Mat4 modelMatrix;
    };
    std::vector<Bone> bones;
    std::string atlasName;
};

enum class Direction {
    Left,
    Right
};

struct DirectionComponent {
    Direction direction = Direction::Right;
};

enum class AIState {
    Idle,
    Chase,
    Attack,
    Cooldown
};

struct AIComponent {
    AIState state = AIState::Idle;
    float stateTimer = 0.0f;
    float attackRange = 2.0f;
    float detectionRange = 15.0f;
};

struct HealthComponent {
    float maxHealth = 100.0f;
    float currentHealth = 100.0f;
    bool isAlive = true;
};

