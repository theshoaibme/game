/**
 * @file AnimationSystem.cpp
 * @brief Implementation of the AnimationSystem for sprite and skeletal animations.
 */

#include "../include/AnimationSystem.h"
#include "../include/Components.h"
#include <algorithm>
#include <cmath>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

/**
 * @brief Updates the animation state and texture names for all applicable entities.
 * 
 * Determines whether to play idle, run, jump, or attack animations based on
 * entity state (velocity, combat status, etc.). Also handles sprite flipping.
 * 
 * @param dt Delta time for the current frame.
 * @param ecs Reference to the ECS coordinator.
 * @param entities List of active entities.
 */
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

        // Determine suffix based on direction and character type
        std::string suffix = "";
        if (isEnemy) {
            // Enemy original assets face Right, so flip for Left
            suffix = (dir == Direction::Left) ? "_fliped" : "";
        } else {
            // Hero original assets face Left, so flip for Right
            suffix = (dir == Direction::Right) ? "_fliped" : "";
        }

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
                    sprite.textureName = prefix + "_kick_" + std::to_string(frame) + suffix;
                    handledByCombat = true;
                } else if (combat.activeAttack == AttackType::Punch) {
                    if (prefix == "hero") {
                        // We only have 1 frame for punch right now
                        sprite.textureName = prefix + "_punch_1" + suffix;
                        handledByCombat = true;
                    } else {
                        // Fallback to kick for enemy
                        float progress = 1.0f - (combat.attackTimer / combat.attackDuration);
                        int frame = std::min(5, (int)(progress * 5.0f) + 1);
                        sprite.textureName = prefix + "_kick_" + std::to_string(frame) + suffix;
                        handledByCombat = true;
                    }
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
                if (vel.velocity.y > 5.0f) sprite.textureName = prefix + "_jump_1" + suffix;
                else if (vel.velocity.y < -5.0f) sprite.textureName = prefix + "_jump_3" + suffix;
                else sprite.textureName = prefix + "_jump_2" + suffix;
                handledByCombat = true; // Prevents idle from overriding
            } else if (std::abs(vel.velocity.x) > 0.1f) {
                // Running animation
                if (!isEnemy) { // Hero has run frames
                    float time = (float)glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
                    int frame = ((int)(time * 12.0f) % 6) + 1; // 12 FPS for smooth "real vive"
                    sprite.textureName = prefix + "_run_" + std::to_string(frame) + suffix;
                    handledByCombat = true;
                }
            }
        }

        // 3. Handle Idle/Root state if not attacking/jumping
        if (!handledByCombat) {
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

/**
 * @brief [Placeholder] Logic for triggering a specific animation clip.
 */
void AnimationSystem::playClip(Entity entity, const std::string& clipName) {
    (void)entity; (void)clipName;
}
