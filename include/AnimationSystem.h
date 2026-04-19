/**
 * @file AnimationSystem.h
 * @brief Defines the AnimationSystem class and related structures for character animation.
 */

#pragma once

#include "ECS.h"
#include <vector>
#include <map>
#include <unordered_map>
#include <string>
#include "CustomMath.h"

/**
 * @struct AnimationFrame
 * @brief Represents a single frame in an animation clip, containing bone rotations.
 */
struct AnimationFrame {
    std::vector<math::Vec3> boneRotations; /**< Relative Euler angles for each bone. */
};

/**
 * @struct AnimationClip
 * @brief Represents a named animation sequence with multiple keyframes.
 */
struct AnimationClip {
    std::string name; /**< Name of the animation clip. */
    float duration;   /**< Total duration of the clip in seconds. */
    std::map<float, AnimationFrame> keyframes; /**< Map of timestamps to animation frames. */
};

/**
 * @class AnimationSystem
 * @brief Manages character skeletal animations and playback state.
 */
class AnimationSystem {
public:
    /**
     * @brief Updates the animation state for all entities with animation components.
     * @param dt Delta time since the last frame.
     * @param ecs Reference to the ECS coordinator.
     * @param entities List of all active entities.
     */
    void update(float dt, ECSCoordinator& ecs, const std::vector<Entity>& entities);

    /**
     * @brief Starts playing a specific animation clip for an entity.
     * @param entity The entity to animate.
     * @param clipName The name of the clip to play.
     */
    void playClip(Entity entity, const std::string& clipName);

private:
    std::unordered_map<Entity, std::string> activeClips_; /**< Currently active clip name for each entity. */
    std::unordered_map<Entity, float> activeTimes_;     /**< Current playback time for each entity's clip. */
};
