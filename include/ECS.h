#pragma once

#include <vector>
#include <bitset>
#include <memory>
#include <unordered_map>
#include <glm/glm.hpp>

// Basic ECS Constants
const size_t MAX_ENTITIES = 1000;
const size_t MAX_COMPONENTS = 32;

using Entity = size_t;
using ComponentType = uint8_t;

// Components
struct TransformComponent {
    glm::vec2 position = {0.0f, 0.0f};
    glm::vec2 scale = {1.0f, 1.0f};
    float rotation = 0.0f;
};

struct SpriteComponent {
    std::string textureName;
    glm::vec4 color = {1.0f, 1.0f, 1.0f, 1.0f};
    glm::vec4 uvRect = {0.0f, 0.0f, 1.0f, 1.0f};
};

struct SkeletonComponent {
    struct Bone {
        int parent = -1;
        glm::vec2 offset;
        float angle = 0.0f;
        float length = 1.0f;
        glm::vec2 worldPos; // Cached for rendering
    };
    std::vector<Bone> bones;
    std::string atlasName;
};

// Simple Coordinator
class ECSCoordinator {
public:
    Entity createEntity() {
        Entity id = nextEntity_++;
        return id;
    }

    template<typename T>
    void addComponent(Entity entity, T component) {
        getComponentPool<T>()[entity] = component;
    }

    template<typename T>
    T& getComponent(Entity entity) {
        return getComponentPool<T>()[entity];
    }

private:
    template<typename T>
    std::unordered_map<Entity, T>& getComponentPool() {
        static std::unordered_map<Entity, T> pool;
        return pool;
    }

    Entity nextEntity_ = 0;
};
