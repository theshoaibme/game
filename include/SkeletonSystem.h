#pragma once

#include "ECS.h"
#include <vector>

class SkeletonSystem {
public:
    static void update(ECSCoordinator& ecs, Entity entity);
    static void setupHumanoid(SkeletonComponent& skel);
};
