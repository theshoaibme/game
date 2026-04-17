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
};

struct VelocityComponent {
    math::Vec3 velocity = {0.0f, 0.0f, 0.0f};
    bool isGrounded = false;
};

struct CombatComponent {
    bool isAttacking = false;
    float attackTimer = 0.0f;
    float attackDuration = 0.4f;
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
