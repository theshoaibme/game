#pragma once

#include "ECS.h"
#include <vector>
#include <map>

struct AnimationFrame {
    std::vector<float> boneAngles; // Relative to parent
};

struct AnimationClip {
    std::string name;
    float duration;
    std::vector<std::pair<float, AnimationFrame>> keyframes;
};

class AnimationSystem {
public:
    void update(float dt, ECSCoordinator& ecs, std::vector<Entity>& entities);
    
    // Helper to blend/play animations
    void play(Entity entity, const std::string& animName, bool loop = true);

private:
    struct AnimationState {
        std::string currentAnim;
        float currentTime = 0.0f;
        bool loop = true;
    };
    
    std::unordered_map<Entity, AnimationState> entityStates_;
    std::map<std::string, AnimationClip> library_;
};

class SkeletonSystem {
public:
    void update(ECSCoordinator& ecs, Entity entity);
    
    // Setup a human-like skeleton (8 bones)
    static void setupHumanoid(SkeletonComponent& skel);
};
