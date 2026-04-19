/**
 * @file OrientationSystem.cpp
 * @brief Implementation of the system that handles entity facing direction.
 */

#include "../include/OrientationSystem.h"

/**
 * @brief Updates entity orientation based on their Direction component.
 * 
 * @param ecs Reference to the ECS coordinator.
 * @param entities List of active entities.
 */
void OrientationSystem::update(ECSCoordinator& ecs, const std::vector<Entity>& entities) {
    for (Entity entity : entities) {
        if (ecs.hasComponent<DirectionComponent>(entity) && ecs.hasComponent<SpriteComponent>(entity)) {
            auto& dir = ecs.getComponent<DirectionComponent>(entity);
            auto& sprite = ecs.getComponent<SpriteComponent>(entity);
            
            // Logic: If direction is Left, we flip the sprite.
            // This assumes the original texture asset is facing Right.
            // No automatic flipping - we use separate texture assets for Left/Right
            sprite.flipX = false;
        }
    }
}
