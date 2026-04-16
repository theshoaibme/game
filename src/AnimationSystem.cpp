#include "AnimationSystem.h"
#include <algorithm>

void AnimationSystem::update(float dt, ECSCoordinator& ecs, const std::vector<Entity>& entities) {
    for (Entity entity : entities) {
        if (!ecs.hasComponent<SkeletonComponent>(entity)) continue;
        
        auto& skel = ecs.getComponent<SkeletonComponent>(entity);
        
        // Simple procedural bobbing/breathing if no clip is playing
        float time = (float)glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
        
        // Bobbing torso (Bone 1)
        if (skel.bones.size() > 1) {
            skel.bones[1].rotation.z = std::sin(time * 2.0f) * 5.0f;
        }
        
        // Arms swaying (Bones 3, 4)
        if (skel.bones.size() > 4) {
            skel.bones[3].rotation.z = 45.0f + std::sin(time * 3.0f) * 10.0f;
            skel.bones[4].rotation.z = -45.0f - std::sin(time * 3.0f) * 10.0f;
        }
    }
}

void AnimationSystem::playClip(Entity entity, const std::string& clipName) {
    // Logic for keyframe interpolation will be implemented here
}
