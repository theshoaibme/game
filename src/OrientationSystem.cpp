#include "../include/OrientationSystem.h"

void OrientationSystem::update(ECSCoordinator& ecs, const std::vector<Entity>& entities) {
    for (Entity entity : entities) {
        if (ecs.hasComponent<DirectionComponent>(entity) && ecs.hasComponent<SpriteComponent>(entity)) {
            auto& dir = ecs.getComponent<DirectionComponent>(entity);
            auto& sprite = ecs.getComponent<SpriteComponent>(entity);
            
            // Logic: If direction is Left, we flip the sprite.
            // This assumes the original texture asset is facing Right.
            if (dir.direction == Direction::Left) {
                sprite.flipX = true;
            } else {
                sprite.flipX = false;
            }
        }
    }
}
