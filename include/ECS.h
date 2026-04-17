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

#include "Components.h"

// Simplified Coordinator
class ECSCoordinator {
public:
    Entity createEntity() { return nextEntity_++; }
    
    template<typename T>
    void addComponent(Entity entity, T component) {
        if (entity >= MAX_ENTITIES) return;
        getStorage<T>()[entity] = component;
        getMask<T>()[entity] = true;
    }
    
    template<typename T>
    T& getComponent(Entity entity) {
        return getStorage<T>()[entity];
    }
    
    template<typename T>
    bool hasComponent(Entity entity) {
        if (entity >= MAX_ENTITIES) return false;
        return getMask<T>()[entity];
    }

private:
    template<typename T>
    T* getStorage() {
        static T storage[MAX_ENTITIES];
        return storage;
    }

    template<typename T>
    bool* getMask() {
        static bool mask[MAX_ENTITIES] = {false};
        return mask;
    }

    Entity nextEntity_ = 0;
};
