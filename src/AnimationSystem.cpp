#include "AnimationSystem.h"
#include <algorithm>

void AnimationSystem::update(float dt, ECSCoordinator& ecs, std::vector<Entity>& entities) {
    for (Entity entity : entities) {
        if (entityStates_.find(entity) == entityStates_.end()) continue;

        auto& state = entityStates_[entity];
        auto& skel = ecs.getComponent<SkeletonComponent>(entity);

        state.currentTime += dt;
        if (state.currentTime > library_[state.currentAnim].duration) {
            if (state.loop) {
                state.currentTime = fmod(state.currentTime, library_[state.currentAnim].duration);
            } else {
                state.currentTime = library_[state.currentAnim].duration;
            }
        }

        const auto& anim = library_[state.currentAnim];
        
        // Find keyframes to interpolate
        // Simplified: just find the two keyframes our current time falls between
        for (size_t i = 0; i < anim.keyframes.size() - 1; ++i) {
            if (state.currentTime >= anim.keyframes[i].first && state.currentTime <= anim.keyframes[i+1].first) {
                float t = (state.currentTime - anim.keyframes[i].first) / (anim.keyframes[i+1].first - anim.keyframes[i].first);
                
                const auto& frameA = anim.keyframes[i].second;
                const auto& frameB = anim.keyframes[i+1].second;

                for (size_t b = 0; b < skel.bones.size() && b < frameA.boneAngles.size(); ++b) {
                    skel.bones[b].angle = frameA.boneAngles[b] * (1.0f - t) + frameB.boneAngles[b] * t;
                }
                break;
            }
        }
    }
}

void AnimationSystem::play(Entity entity, const std::string& animName, bool loop) {
    entityStates_[entity] = {animName, 0.0f, loop};
}
