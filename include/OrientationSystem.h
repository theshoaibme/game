#pragma once
#include "ECS.h"
#include "Components.h"
#include <vector>

class OrientationSystem {
public:
    void update(ECSCoordinator& ecs, const std::vector<Entity>& entities);
};
