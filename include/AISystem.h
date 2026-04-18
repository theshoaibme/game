#pragma once
#include "ECS.h"
#include "Components.h"
#include <vector>

#include "AudioManager.h"

class AISystem {
public:
    void update(float dt, ECSCoordinator& ecs, const std::vector<Entity>& entities, Entity targetEntity, 
                AudioManager& audio, uint32_t sfxHit, uint32_t sfxAttempt, class ParticleSystem& ps, class HUD& hud);
};
