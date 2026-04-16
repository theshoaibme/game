#pragma once

#include "ECS.h"
#include <vector>
#include <map>
#include <unordered_map>
#include <string>
#include "CustomMath.h"

struct AnimationFrame {
    std::vector<math::Vec3> boneRotations; // Relative Euler angles
};

struct AnimationClip {
    std::string name;
    float duration;
    std::map<float, AnimationFrame> keyframes;
};

class AnimationSystem {
public:
    void update(float dt, ECSCoordinator& ecs, const std::vector<Entity>& entities);
    void playClip(Entity entity, const std::string& clipName);

private:
    std::unordered_map<Entity, std::string> activeClips_;
    std::unordered_map<Entity, float> activeTimes_;
};
