/**
 * @file OrientationSystem.h
 * @brief Defines the OrientationSystem class for managing entity facing direction.
 */

#pragma once
#include "ECS.h"
#include "Components.h"
#include <vector>

/**
 * @class OrientationSystem
 * @brief Updates entity sprite orientation based on their movement direction.
 */
class OrientationSystem {
public:
    /**
     * @brief Updates the facing direction of all applicable entities.
     * @param ecs Reference to the ECS coordinator.
     * @param entities List of all active entities.
     */
    void update(ECSCoordinator& ecs, const std::vector<Entity>& entities);
};
