#include "../include/Camera.h"
#include "../include/ParallaxSystem.h"
#include "../include/AnimationSystem.h"
#include <algorithm>

void AnimationSystem::update(float dt, ECSCoordinator& ecs, const std::vector<Entity>& entities) {
    for (Entity entity : entities) {
        if (!ecs.hasComponent<SkeletonComponent>(entity)) continue;
        auto& skel = ecs.getComponent<SkeletonComponent>(entity);
        
        // 1. Handle Combat Animation (Slash)
        if (ecs.hasComponent<CombatComponent>(entity)) {
            auto& combat = ecs.getComponent<CombatComponent>(entity);
            if (combat.isAttacking) {
                combat.attackTimer -= dt;
                float progress = 1.0f - (combat.attackTimer / combat.attackDuration);
                
                // Bone 4: Right Arm
                if (skel.bones.size() > 4) {
                    auto& arm = skel.bones[4];
                    
                    if (progress < 0.3f) { // Wind-up
                        arm.rotation.z = -45.0f + (progress / 0.3f) * -30.0f;
                    } else if (progress < 0.6f) { // Strike (Rapid Rotate)
                        float strikeProgress = (progress - 0.3f) / 0.3f;
                        arm.rotation.z = -75.0f + strikeProgress * 150.0f;
                    } else { // Recovery
                        float recoveryProgress = (progress - 0.6f) / 0.4f;
                        arm.rotation.z = 75.0f - recoveryProgress * 120.0f;
                    }

                    if (combat.attackTimer <= 0.0f) {
                        combat.isAttacking = false;
                        arm.rotation.z = -45.0f; // Reset to neutral
                    }
                }
            }
        }
        
        // Simple procedural bobbing/breathing if no clip is playing
        float time = (float)glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
        
        // Bobbing torso (Bone 1)
        if (skel.bones.size() > 1) {
            skel.bones[1].rotation.z = std::sin(time * 2.0f) * 5.0f;
        }
        
        // Arms swaying (Bones 3, 4)
        if (skel.bones.size() > 4) {
            skel.bones[3].rotation.z = 45.0f + std::sin(time * 3.0f) * 10.0f;
            skel.bones[4].rotation.z = -45.0f - std::sin(time * 3.0f) * 10.0f;
        }
    }
}

void AnimationSystem::playClip(Entity entity, const std::string& clipName) {
    (void)entity; (void)clipName;
    // Logic for keyframe interpolation will be implemented here
}
