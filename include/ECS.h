#pragma once

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <vector>
#include <bitset>
#include <memory>
#include <string>
#include <cstdint>
#include "CustomMath.h"

// Basic ECS Constants
const size_t MAX_ENTITIES = 1000;
using Entity = size_t;
using ComponentType = uint8_t;

// Components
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

// Simplified Coordinator
class ECSCoordinator {
public:
    Entity createEntity() { return nextEntity_++; }
    
    template<typename T>
    void addComponent(Entity entity, T component) {
        (void)entity; (void)component;
        // Simple mock storage for refactor
    }
    
    template<typename T>
    T& getComponent(Entity entity) {
        (void)entity;
        static T dummy;
        return dummy; 
    }
    
    template<typename T>
    bool hasComponent(Entity entity) { (void)entity; return true; }

private:
    Entity nextEntity_ = 0;
};
