#pragma once
#include "ECS.h"
#include "Components.h"
#include <vector>

class AISystem {
public:
    void update(float dt, ECSCoordinator& ecs, const std::vector<Entity>& entities, Entity targetEntity);
};
