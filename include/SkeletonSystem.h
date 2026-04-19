/**
 * @file SkeletonSystem.h
 * @brief Defines the SkeletonSystem for managing hierarchical bone transformations.
 */

#pragma once

#include "ECS.h"
#include <vector>

/**
 * @class SkeletonSystem
 * @brief Handles calculations for skeletal bone hierarchies.
 */
class SkeletonSystem {
public:
    /**
     * @brief Updates the world matrices for an entity's skeletal bones.
     * @param ecs Reference to the ECS coordinator.
     * @param entity The entity with a SkeletonComponent to update.
     */
    static void update(ECSCoordinator& ecs, Entity entity);

    /**
     * @brief Configures a standard humanoid skeleton structure.
     * @param skel Reference to the SkeletonComponent to initialize.
     */
    static void setupHumanoid(SkeletonComponent& skel);
};
