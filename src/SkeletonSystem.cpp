/**
 * @file SkeletonSystem.cpp
 * @brief Implementation of the skeletal animation and bone hierarchy system.
 */

#include "../include/SkeletonSystem.h"
#include <iostream>

/**
 * @brief Updates bone matrices based on hierarchy and local rotations.
 * 
 * @param ecs Reference to the ECS coordinator.
 * @param entity The entity possessing the skeleton.
 */
void SkeletonSystem::update(ECSCoordinator& ecs, Entity entity) {
    if (!ecs.hasComponent<SkeletonComponent>(entity)) return;
    
    auto& skel = ecs.getComponent<SkeletonComponent>(entity);
    auto& trans = ecs.getComponent<TransformComponent>(entity);

    // Update Bone Hierarchy
    for (size_t i = 0; i < skel.bones.size(); ++i) {
        auto& bone = skel.bones[i];
        
        math::Mat4 localModel = math::Mat4::identity();
        
        // Apply bone rotation (Euler)
        localModel = localModel * math::Mat4::rotate(bone.rotation.x, {1, 0, 0});
        localModel = localModel * math::Mat4::rotate(bone.rotation.y, {0, 1, 0});
        localModel = localModel * math::Mat4::rotate(bone.rotation.z, {0, 0, 1});

        // Bone segment model matrix (for rendering a quad at the bone's location)
        if (bone.parent == -1) {
            // Root bone (Hips)
            bone.worldPos = trans.position;
            bone.modelMatrix = math::Mat4::translate(trans.position) * localModel;
        } else {
            // Child bone
            auto& parent = skel.bones[bone.parent];
            // Position child at parent's world position plus offset
            bone.worldPos = {
                parent.worldPos.x + bone.offset.x,
                parent.worldPos.y + bone.offset.y,
                parent.worldPos.z + bone.offset.z
            };
            bone.modelMatrix = math::Mat4::translate(bone.worldPos) * localModel;
        }
    }
}

/** @brief Configures a default humanoid bone structure for an entity. */
void SkeletonSystem::setupHumanoid(SkeletonComponent& skel) {
    skel.bones.clear();
    
    // 0: Hips (Root)
    skel.bones.push_back({-1, {0, 0, 0}, {0, 0, 0}, 0.5f, {0,0,0}, math::Mat4::identity()});
    skel.bones.push_back({0, {0, 0.5f, 0}, {0, 0, 0}, 0.8f, {0,0,0}, math::Mat4::identity()});
    skel.bones.push_back({1, {0, 0.4f, 0}, {0, 0, 0}, 0.4f, {0,0,0}, math::Mat4::identity()});
    skel.bones.push_back({1, {-0.4f, 0, 0}, {0, 0, 45.0f}, 0.6f, {0,0,0}, math::Mat4::identity()});
    skel.bones.push_back({1, {0.4f, 0, 0}, {0, 0, -45.0f}, 0.6f, {0,0,0}, math::Mat4::identity()});
    skel.bones.push_back({0, {-0.2f, -0.6f, 0}, {0, 0, 0}, 0.7f, {0,0,0}, math::Mat4::identity()});
    skel.bones.push_back({0, {0.2f, -0.6f, 0}, {0, 0, 0}, 0.7f, {0,0,0}, math::Mat4::identity()});
}
