#include "../include/AnimationSystem.h"
#include "../include/Components.h"
#include <algorithm>
#include <cmath>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

void AnimationSystem::update(float dt, ECSCoordinator& ecs, const std::vector<Entity>& entities) {
    for (Entity entity : entities) {
        if (!ecs.hasComponent<SpriteComponent>(entity)) continue;
        auto& sprite = ecs.getComponent<SpriteComponent>(entity);
        
        Direction dir = Direction::Right;
        if (ecs.hasComponent<DirectionComponent>(entity)) {
            dir = ecs.getComponent<DirectionComponent>(entity).direction;
        }

        bool isEnemy = ecs.hasComponent<AIComponent>(entity);
        std::string prefix = isEnemy ? "enemy" : "hero";

        // 1. Handle Combat Animation (Kick, etc.)
        bool handledByCombat = false;
        if (ecs.hasComponent<CombatComponent>(entity)) {
            auto& combat = ecs.getComponent<CombatComponent>(entity);
            if (combat.isAttacking) {
                combat.attackTimer -= dt;
                
                if (combat.activeAttack == AttackType::Kick) {
                    float progress = 1.0f - (combat.attackTimer / combat.attackDuration);
                    // 5 frames of kick animation
                    int frame = std::min(5, (int)(progress * 5.0f) + 1);
                    
                    // Kick frames use "fliped" (single 'p') for Left direction
                    std::string suffix = (dir == Direction::Left) ? "_fliped" : "";
                    sprite.textureName = prefix + "_kick_" + std::to_string(frame) + suffix;
                    handledByCombat = true;
                }

                if (combat.attackTimer <= 0.0f) {
                    combat.isAttacking = false;
                    combat.attackTimer = 0.0f;
                }
            }
        }

        // 2. Handle Jumping/Grounded State (if not attacking)
        if (!handledByCombat && ecs.hasComponent<VelocityComponent>(entity)) {
            auto& vel = ecs.getComponent<VelocityComponent>(entity);
            if (!vel.isGrounded) {
                // For now jump frames don't have separate flipped files in assets
                // so we use the default and just flip UVs or just use them as is.
                // Let's assume we use default for now.
                if (vel.velocity.y > 5.0f) sprite.textureName = prefix + "_jump_1";
                else if (vel.velocity.y < -5.0f) sprite.textureName = prefix + "_jump_3";
                else sprite.textureName = prefix + "_jump_2";
                handledByCombat = true; // Prevents idle from overriding
            }
        }

        // 3. Handle Idle/Root state if not attacking/jumping
        if (!handledByCombat) {
            // Idle frames use "_flipped" (double 'p') for Left direction
            std::string suffix = (dir == Direction::Left) ? "_flipped" : "";
            sprite.textureName = prefix + "_root" + suffix;
        }

        // 4. Optional: Procedural skeletal sway (if bones exist)
        if (ecs.hasComponent<SkeletonComponent>(entity)) {
            auto& skel = ecs.getComponent<SkeletonComponent>(entity);
            float time = (float)glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
            if (skel.bones.size() > 1) {
                skel.bones[1].rotation.z = std::sin(time * 2.0f) * 3.0f;
            }
        }
    }
}

void AnimationSystem::playClip(Entity entity, const std::string& clipName) {
    (void)entity; (void)clipName;
}
