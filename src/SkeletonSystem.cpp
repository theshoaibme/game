#include "AnimationSystem.h"
#include <glm/gtc/matrix_transform.hpp>

void SkeletonSystem::update(ECSCoordinator& ecs, Entity entity) {
    auto& skel = ecs.getComponent<SkeletonComponent>(entity);
    auto& trans = ecs.getComponent<TransformComponent>(entity);

    for (size_t i = 0; i < skel.bones.size(); ++i) {
        auto& bone = skel.bones[i];
        if (bone.parent == -1) {
            // Root bone starts at entity position
            bone.worldPos = trans.position + bone.offset;
        } else {
            // Child bone position based on parent and angle
            auto& parent = skel.bones[bone.parent];
            float angleRad = glm::radians(parent.angle);
            glm::vec2 direction(std::cos(angleRad), std::sin(angleRad));
            bone.worldPos = parent.worldPos + direction * parent.length;
        }
    }
}

void SkeletonSystem::setupHumanoid(SkeletonComponent& skel) {
    // 0: Hips (Root)
    skel.bones.push_back({-1, {0.0f, 0.0f}, 90.0f, 0.4f}); 
    // 1: Torso
    skel.bones.push_back({0, {0.0f, 0.0f}, 90.0f, 0.5f});
    // 2: Head
    skel.bones.push_back({1, {0.0f, 0.0f}, 90.0f, 0.2f});
    // 3: L-Arm
    skel.bones.push_back({1, {0.0f, 0.0f}, 180.0f, 0.35f});
    // 4: R-Arm
    skel.bones.push_back({1, {0.0f, 0.0f}, 0.0f, 0.35f});
    // 5: L-Leg
    skel.bones.push_back({0, {0.0f, 0.0f}, 270.0f, 0.45f});
    // 6: R-Leg
    skel.bones.push_back({0, {0.0f, 0.0f}, 270.0f, 0.45f});
}
