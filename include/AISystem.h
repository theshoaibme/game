/**
 * @file AISystem.h
 * @brief Defines the AISystem class responsible for controlling AI entities.
 */

#pragma once
#include "ECS.h"
#include "Components.h"
#include <vector>

#include "AudioManager.h"

/**
 * @class AISystem
 * @brief Handles the logic and decision-making for AI-controlled entities.
 */
class AISystem {
public:
    /**
     * @brief Updates all AI entities based on the current game state.
     * 
     * @param dt Delta time since the last frame.
     * @param ecs Reference to the ECS coordinator.
     * @param entities List of all active entities.
     * @param targetEntity The entity that AI should target (e.g., the player).
     * @param audio Reference to the AudioManager for playing SFX.
     * @param sfxHit Sound buffer ID for hit effects.
     * @param sfxAttempt Sound buffer ID for attack attempt effects.
     * @param ps Reference to the ParticleSystem for spawning effects.
     * @param hud Reference to the HUD for showing combat text.
     */
    void update(float dt, ECSCoordinator& ecs, const std::vector<Entity>& entities, Entity targetEntity, 
                AudioManager& audio, uint32_t sfxHit, uint32_t sfxAttempt, class ParticleSystem& ps, class HUD& hud);
};
