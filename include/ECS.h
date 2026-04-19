/**
 * @file ECS.h
 * @brief Simple Entity Component System (ECS) coordinator.
 */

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
const size_t MAX_ENTITIES = 1000; /**< Maximum number of entities supported by the system. */
using Entity = size_t;            /**< Entity ID type. */
using ComponentType = uint8_t;    /**< Component type identifier. */

#include "Components.h"

/**
 * @class ECSCoordinator
 * @brief Orchestrates entities and components in a simplified ECS architecture.
 */
class ECSCoordinator {
public:
    /**
     * @brief Creates a new unique entity.
     * @return The ID of the newly created entity.
     */
    Entity createEntity() { return nextEntity_++; }
    
    /**
     * @brief Adds a component to an entity.
     * @tparam T The type of component to add.
     * @param entity The ID of the entity.
     * @param component The component data to add.
     */
    template<typename T>
    void addComponent(Entity entity, T component) {
        if (entity >= MAX_ENTITIES) return;
        getStorage<T>()[entity] = component;
        getMask<T>()[entity] = true;
    }
    
    /**
     * @brief Retrieves a component for an entity.
     * @tparam T The type of component to retrieve.
     * @param entity The ID of the entity.
     * @return Reference to the entity's component.
     */
    template<typename T>
    T& getComponent(Entity entity) {
        return getStorage<T>()[entity];
    }
    
    /**
     * @brief Checks if an entity has a specific component.
     * @tparam T The type of component to check for.
     * @param entity The ID of the entity.
     * @return true if the entity has the component, false otherwise.
     */
    template<typename T>
    bool hasComponent(Entity entity) {
        if (entity >= MAX_ENTITIES) return false;
        return getMask<T>()[entity];
    }

private:
    /**
     * @brief Static storage for component data.
     * @tparam T The type of component.
     * @return Pointer to the static array storing components of type T.
     */
    template<typename T>
    T* getStorage() {
        static T storage[MAX_ENTITIES];
        return storage;
    }

    /**
     * @brief Static storage for component presence masks.
     * @tparam T The type of component.
     * @return Pointer to the static boolean array indicating presence of component T.
     */
    template<typename T>
    bool* getMask() {
        static bool mask[MAX_ENTITIES] = {false};
        return mask;
    }

    Entity nextEntity_ = 0; /**< Counter to assign the next unique entity ID. */
};
